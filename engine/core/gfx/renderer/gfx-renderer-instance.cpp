#include "gfx-renderer-instance.h"
#include <cstring>
#include <limits>
#include "log.h"
#include "../gfx.h"
#include "../gfx-device.h"
#include "../base/gfx-pipeline.h"
#include "../base/gfx-material.h"
#include "../base/gfx-mesh.h"
#include "../base/gfx-texture.h"
#include "../base/gfx-buffer.h"
#include "./gfx-renderer.h"
#include "./gfx-renderer-context.h"
#include "./gfx-renderer-buffer.h"

namespace BooGfx
{
    GfxRendererInstance::GfxRendererInstance(GfxDevice *device, GfxRenderer *renderer)
        : _device(device), _renderer(renderer), _mesh(nullptr), _pipeline(nullptr),
          _viewport(nullptr), _scissor(nullptr), _ubo(nullptr)
    {
    }

    void GfxRendererInstance::init(GfxPipeline *pipeline, GfxMaterial *material, GfxMesh *mesh)
    {
        this->_material = material;
        this->_mesh = mesh;
        this->_pipeline = pipeline;
        this->_instanceCount = 0;
    }

    void GfxRendererInstance::setViewMatrix(const std::array<float, 16> &viewMatrix)
    {
        this->_viewMatrix = viewMatrix;
    }

    void GfxRendererInstance::setProjMatrix(const std::array<float, 16> &projMatrix)
    {
        this->_projMatrix = projMatrix;
    }

    void GfxRendererInstance::setCameraPos(const std::array<float, 4> &cameraPos)
    {
        this->_cameraPos = cameraPos;
    }

    void GfxRendererInstance::setViewport(VkViewport *viewport)
    {
        this->_viewport = viewport;
    }

    void GfxRendererInstance::setScissor(VkRect2D *scissor)
    {
        this->_scissor = scissor;
    }

    void GfxRendererInstance::setLightDir(const std::array<float, 4> &lightDir)
    {
        this->_lightDir = lightDir;
    }

    void GfxRendererInstance::setLightColor(const std::array<float, 4> &lightColor)
    {
        this->_lightColor = lightColor;
    }

    void GfxRendererInstance::setTime(float time)
    {
        this->_global[0] = time;
    }

    // 后续带上每个物体独有的数据
    bool GfxRendererInstance::canAddSkinInstance(size_t matrixCount) const
    {
        if (!_instanceSkinMatrices.empty() && _instanceSkinMatrices.front().size() != matrixCount)
        {
            return false;
        }
        if (!matrixCount)
        {
            return true;
        }
        uint64_t words = 4 + uint64_t(_mesh->getVertexCount()) * 2 +
                         uint64_t(_mesh->getJointIndices().size()) * 2;
        words += (uint64_t(_instanceCount) + 1) * (4 + uint64_t(matrixCount) * 16);
        return words <= GfxRendererContext::maxStorageBufferRange / 4;
    }

    void GfxRendererInstance::addObject(const std::vector<char> &instanceData,
                                        const std::vector<std::array<float, 16>> &matrices)
    {
        this->_instanceDatas.insert(this->_instanceDatas.end(), instanceData.begin(),
                                    instanceData.end());
        this->_instanceSkinMatrices.push_back(matrices);
        this->_instanceCount++;
    }

    void GfxRendererInstance::render(VkCommandBuffer queueCommandBuffer)
    {
        if (this->_pipeline == nullptr || this->_pipeline->getVKPipeline() == nullptr)
        {
            return;
        }
        // std::cout << "GfxRendererInstance::render()" << std::endl;
        // Skin3D SSBO: zero header disables skinning. Offsets are uint indices after the header.
        std::vector<uint32_t> words(4, 0);
        if (_material->getRendererState().layer == GfxRendererLayer::_3D &&
            !_instanceSkinMatrices.empty() && !_instanceSkinMatrices.front().empty())
        {
            const auto &joints = _mesh->getJointIndices();
            const auto &weights = _mesh->getJointWeights();
            const size_t vertexCount = _mesh->getVertexCount();
            if (!vertexCount || joints.size() != weights.size() || joints.size() % vertexCount ||
                joints.empty())
            {
                return;
            }
            const size_t influences = joints.size() / vertexCount;
            uint64_t wordCount = 4 + uint64_t(_instanceSkinMatrices.size()) * 4 +
                                 uint64_t(vertexCount) * 2 + uint64_t(joints.size()) * 2;
            for (const auto &matrices : _instanceSkinMatrices)
            {
                wordCount += uint64_t(matrices.size()) * 16;
            }
            if (wordCount > GfxRendererContext::maxStorageBufferRange / 4)
            {
                LOGE("Skin SSBO exceeds device limit");
                return;
            }
            auto bits = [](float value)
            {
                uint32_t result;
                std::memcpy(&result, &value, 4);
                return result;
            };
            words.resize(4 + _instanceSkinMatrices.size() * 4);
            for (size_t i = 0; i < _instanceSkinMatrices.size(); ++i)
            {
                if (_instanceSkinMatrices[i].empty())
                {
                    return;
                }
                words[4 + i * 4] = uint32_t(words.size() - 4);
                words[5 + i * 4] = uint32_t(_instanceSkinMatrices[i].size());
                for (const auto &matrix : _instanceSkinMatrices[i])
                {
                    for (float value : matrix)
                    {
                        words.push_back(bits(value));
                    }
                }
                for (size_t k = 0; k < joints.size(); ++k)
                {
                    if (weights[k] > 0.f && joints[k] >= _instanceSkinMatrices[i].size())
                    {
                        LOGE("Invalid mesh joint index");
                        return;
                    }
                }
            }
            const uint32_t vertexOffset = uint32_t(words.size() - 4);
            words.resize(words.size() + vertexCount * 2);
            for (size_t v = 0; v < vertexCount; ++v)
            {
                words[4 + vertexOffset + v * 2] = uint32_t(words.size() - 4);
                words[5 + vertexOffset + v * 2] = uint32_t(influences);
                for (size_t k = 0; k < influences; ++k)
                {
                    const size_t index = v * influences + k;
                    words.push_back(joints[index]);
                    words.push_back(bits(weights[index]));
                }
            }
            for (size_t i = 0; i < _instanceSkinMatrices.size(); ++i)
            {
                words[6 + i * 4] = vertexOffset;
                words[7 + i * 4] = uint32_t(vertexCount);
            }
            words[0] = uint32_t(_instanceSkinMatrices.size());
            words[1] = uint32_t(words.size() - 4);
        }
        if (_material->getRendererState().layer == GfxRendererLayer::_3D)
        {
            _skin3DSSBOSizeBytes = words.size() * sizeof(uint32_t);
            _skin3DSSBO = GfxRendererBuffer::getSSBOBuffer(_device, _skin3DSSBOSizeBytes);
            _skin3DSSBO->updateData(words.data(), _skin3DSSBOSizeBytes);
        }

        this->_bindUniformBuffer();
        this->_bindPipeline(queueCommandBuffer);
        this->_stencilTest(queueCommandBuffer);
        this->_setViewportScissor(queueCommandBuffer);
        this->_bindDescriptorSets(queueCommandBuffer);
        this->_bindVertexIndicesBuffers(queueCommandBuffer);
        this->_bindPushConstants(queueCommandBuffer);
        this->_drawIndexed(queueCommandBuffer);
    }

    void GfxRendererInstance::_bindUniformBuffer()
    {
        if (this->_material->getRendererState().layer == GfxRendererLayer::_UI)
        {
            this->_bindUIUniformBuffer();
        }
        else
        {
            this->_bind3DUniformBuffer();
        }
    }

    void GfxRendererInstance::_bindUIUniformBuffer()
    {
        this->_uboSize = (16 + 16 + 4); // 视图矩阵+投影矩阵+global
        this->_ubo = GfxRendererBuffer::getUBOBuffer(this->_device, this->_uboSize * sizeof(float));
        this->_ubo->setIsOccupied(true);
        std::vector<float> buffer;
        buffer.reserve(this->_uboSize);
        buffer.insert(buffer.end(), _viewMatrix.begin(), _viewMatrix.end());
        buffer.insert(buffer.end(), _projMatrix.begin(), _projMatrix.end());
        buffer.insert(buffer.end(), _global.begin(), _global.end());
        this->_ubo->updateData(buffer.data(), this->_uboSize * sizeof(float));
    }

    void GfxRendererInstance::_bind3DUniformBuffer()
    {
        this->_uboSize =
            (16 + 16 + 4 + 4 + 4 + 4); // 视图矩阵+投影矩阵+相机位置+平行光方向+平行光颜色+global
        this->_ubo = GfxRendererBuffer::getUBOBuffer(this->_device, this->_uboSize * sizeof(float));
        this->_ubo->setIsOccupied(true);
        std::vector<float> buffer;
        buffer.reserve(this->_uboSize);
        buffer.insert(buffer.end(), _viewMatrix.begin(), _viewMatrix.end());
        buffer.insert(buffer.end(), _projMatrix.begin(), _projMatrix.end());
        buffer.insert(buffer.end(), _cameraPos.begin(), _cameraPos.end());
        buffer.insert(buffer.end(), _lightDir.begin(), _lightDir.end());
        buffer.insert(buffer.end(), _lightColor.begin(), _lightColor.end());
        buffer.insert(buffer.end(), _global.begin(), _global.end());
        this->_ubo->updateData(buffer.data(), this->_uboSize * sizeof(float));
    }

    void GfxRendererInstance::_bindPipeline(VkCommandBuffer queueCommandBuffer)
    {
        this->_device->vkCmdBindPipeline(queueCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                         this->_pipeline->getVKPipeline());
    }

    void GfxRendererInstance::_stencilTest(VkCommandBuffer queueCommandBuffer)
    {
        const GfxRendererState &pipelineState = this->_material->getRendererState();
        if (pipelineState.stencilFrontPassOp == GfxRendererStateStencilOp::Increment_Add)
        {
            GfxRendererContext::StencilRef++;
            // std::cout << "stencilTest add：" << GfxRendererContext::StencilRef << std::endl;
            this->_device->vkCmdSetStencilWriteMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 写入所有位
            this->_device->vkCmdSetStencilReference(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 1); // 增加和减少每次都是固定值1
            this->_device->vkCmdSetStencilCompareMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        }
        else if (pipelineState.stencilFrontPassOp == GfxRendererStateStencilOp::Decrement_Subtract)
        {
            GfxRendererContext::StencilRef--;
            // std::cout << "stencilTest sub：" << GfxRendererContext::StencilRef << std::endl;
            this->_device->vkCmdSetStencilWriteMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 写入所有位
            this->_device->vkCmdSetStencilReference(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 1); // 增加和减少每次都是固定值1
            this->_device->vkCmdSetStencilCompareMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        }
        else
        {
            // std::cout << "stencilTest：" << GfxRendererContext::StencilRef << std::endl;
            this->_device->vkCmdSetStencilWriteMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0x00); // 不写入模板（保持遮罩）
            this->_device->vkCmdSetStencilReference(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, GfxRendererContext::StencilRef);
            this->_device->vkCmdSetStencilCompareMask(
                queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        }
    }

    void GfxRendererInstance::_setViewportScissor(VkCommandBuffer queueCommandBuffer)
    {
        this->_device->vkCmdSetViewport(queueCommandBuffer, 0, 1, this->_viewport);
        this->_device->vkCmdSetScissor(queueCommandBuffer, 0, 1, this->_scissor);
    }

    void GfxRendererInstance::_bindDescriptorSets(VkCommandBuffer queueCommandBuffer)
    {
        if (this->_material->getRendererState().layer == GfxRendererLayer::_UI)
        {
            this->_bindDescriptorSetsUI(queueCommandBuffer);
        }
        else if (this->_material->getRendererState().layer == GfxRendererLayer::_3D)
        {
            this->_bindDescriptorSets3D(queueCommandBuffer);
        }
    }

    void GfxRendererInstance::_bindDescriptorSetsUI(VkCommandBuffer queueCommandBuffer)
    {
        // std::cout << "GfxRendererInstance::_bindDescriptorSets" << std::endl;
        // 后期优化点;创建时绑定描述符集，避免每次渲染都绑定
        // ========================================
        // 1. 获取 Bindless 描述符集
        // ========================================
        VkDescriptorSet descriptor = this->_renderer->getDescriptorSetUI();
        if (descriptor == VK_NULL_HANDLE)
        {
            return;
        }
        const std::array<GfxTexture *, 10> &textures =
            this->_material->getTextures(); // 材质固定写死了10个纹理槽,ui的时候只使用前4个纹理
        std::array<VkWriteDescriptorSet, 5> descriptorWrites{};
        // 绑定ubo
        VkDescriptorBufferInfo bufferInfo{};
        bufferInfo.buffer = this->_ubo->getBuffer();
        bufferInfo.offset = 0;
        bufferInfo.range = sizeof(float) * this->_uboSize; // 视图矩阵+投影矩阵+全局时间
        descriptorWrites[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrites[0].dstSet = descriptor;
        descriptorWrites[0].dstBinding = 0;
        descriptorWrites[0].dstArrayElement = 0;
        descriptorWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptorWrites[0].descriptorCount = 1;
        descriptorWrites[0].pBufferInfo = &bufferInfo;
        // 绑定采样器
        std::array<VkDescriptorImageInfo, 4> imageInfos;
        GfxTexture *defaultTexture = this->_renderer->getDefaultTexture();
        for (size_t i = 0; i < 4; i++)
        {
            imageInfos[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            if (textures[i] != nullptr)
            {
                GfxTexture *texture = textures[i];
                imageInfos[i].imageView = texture->getImageView();
                imageInfos[i].sampler = texture->getSampler();
            }
            else
            {
                imageInfos[i].imageView = defaultTexture->getImageView();
                imageInfos[i].sampler = defaultTexture->getSampler();
            }
            descriptorWrites[i + 1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            descriptorWrites[i + 1].dstSet = descriptor;
            descriptorWrites[i + 1].dstBinding = static_cast<uint32_t>(i + 1);
            descriptorWrites[i + 1].dstArrayElement = 0;
            descriptorWrites[i + 1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            descriptorWrites[i + 1].descriptorCount = 1;
            descriptorWrites[i + 1].pImageInfo = &imageInfos[i];
        }
        this->_device->vkUpdateDescriptorSets(static_cast<uint32_t>(descriptorWrites.size()),
                                              descriptorWrites.data(), 0, nullptr);
        this->_device->vkCmdBindDescriptorSets(queueCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                               this->_pipeline->getVKPipelineLayout(), 0, 1,
                                               &descriptor, 0, nullptr);
    }

    void GfxRendererInstance::_bindDescriptorSets3D(VkCommandBuffer queueCommandBuffer)
    {
        // std::cout << "GfxRendererInstance::_bindDescriptorSets" << std::endl;
        // 后期优化点;创建时绑定描述符集，避免每次渲染都绑定
        // ========================================
        // 1. 获取 Bindless 描述符集
        // ========================================
        VkDescriptorSet descriptor = this->_renderer->getDescriptorSet3D();
        if (descriptor == VK_NULL_HANDLE)
        {
            return;
        }
        const std::array<GfxTexture *, 10> &textures =
            this->_material->getTextures(); // 材质固定写死了10个纹理槽,ui的时候只使用前4个纹理
        std::array<VkWriteDescriptorSet, 12> descriptorWrites{};
        // 绑定ubo :1个
        VkDescriptorBufferInfo bufferInfo{};
        bufferInfo.buffer = this->_ubo->getBuffer();
        bufferInfo.offset = 0;
        bufferInfo.range = sizeof(float) * this->_uboSize; // 视图矩阵+投影矩阵+全局时间
        descriptorWrites[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrites[0].dstSet = descriptor;
        descriptorWrites[0].dstBinding = 0;
        descriptorWrites[0].dstArrayElement = 0;
        descriptorWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptorWrites[0].descriptorCount = 1;
        descriptorWrites[0].pBufferInfo = &bufferInfo;
        // 绑定 Skin3D SSBO (binding 1); other storage resources use separate bindings.
        VkDescriptorBufferInfo ssboBufferInfo{};
        ssboBufferInfo.buffer = this->_skin3DSSBO->getBuffer();
        ssboBufferInfo.offset = 0;
        ssboBufferInfo.range = this->_skin3DSSBOSizeBytes; // Skin header and payload, in bytes
        descriptorWrites[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrites[1].dstSet = descriptor;
        descriptorWrites[1].dstBinding = 1;
        descriptorWrites[1].dstArrayElement = 0;
        descriptorWrites[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        descriptorWrites[1].descriptorCount = 1;
        descriptorWrites[1].pBufferInfo = &ssboBufferInfo;
        // 绑定采样器 10个
        std::array<VkDescriptorImageInfo, 10> imageInfos;
        GfxTexture *defaultTexture = this->_renderer->getDefaultTexture();
        for (size_t i = 0; i < 10; i++)
        {
            imageInfos[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            if (textures[i] != nullptr)
            {
                GfxTexture *texture = textures[i];
                imageInfos[i].imageView = texture->getImageView();
                imageInfos[i].sampler = texture->getSampler();
            }
            else
            {
                imageInfos[i].imageView = defaultTexture->getImageView();
                imageInfos[i].sampler = defaultTexture->getSampler();
            }
            descriptorWrites[i + 2].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            descriptorWrites[i + 2].dstSet = descriptor;
            descriptorWrites[i + 2].dstBinding = static_cast<uint32_t>(i + 2);
            descriptorWrites[i + 2].dstArrayElement = 0;
            descriptorWrites[i + 2].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            descriptorWrites[i + 2].descriptorCount = 1;
            descriptorWrites[i + 2].pImageInfo = &imageInfos[i];
        }
        this->_device->vkUpdateDescriptorSets(static_cast<uint32_t>(descriptorWrites.size()),
                                              descriptorWrites.data(), 0, nullptr);
        this->_device->vkCmdBindDescriptorSets(queueCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                               this->_pipeline->getVKPipelineLayout(), 0, 1,
                                               &descriptor, 0, nullptr);
    }

    void GfxRendererInstance::_bindVertexIndicesBuffers(VkCommandBuffer queueCommandBuffer)
    {
        //    // 查看数据
        //    float *floatData = reinterpret_cast<float *>(this->_instanceDatas.data());
        //    size_t count = this->_instanceDatas.size() / sizeof(float);
        //    LOGI("aaaaaaaa %d:", this->_instanceDatas.size());
        //    for (size_t i = 0; i < count; ++i) {
        //        LOGI("bbb float[%d] data = %f ", i, floatData[i]);
        //    }
        GfxBuffer *instanceBuffer =
            GfxRendererBuffer::getInstanceBuffer(this->_device, this->_instanceDatas.size());
        instanceBuffer->setIsOccupied(true);
        instanceBuffer->updateData(this->_instanceDatas.data(), this->_instanceDatas.size());
        VkDeviceSize offsets[2] = {0, 0};
        VkBuffer vertexBuffer = this->_mesh->getVertexBuffer();
        VkBuffer indexBuffer = this->_mesh->getIndexBuffer();
        VkBuffer vertexBuffers[] = {vertexBuffer, instanceBuffer->getBuffer()}; // 作为顶点缓冲绑定
        this->_device->vkCmdBindVertexBuffers(queueCommandBuffer, 0, 2, vertexBuffers, offsets);
        this->_device->vkCmdBindIndexBuffer(queueCommandBuffer, indexBuffer, 0,
                                            VK_INDEX_TYPE_UINT32);
    }

    void GfxRendererInstance::_bindPushConstants(VkCommandBuffer queueCommandBuffer)
    {
        const std::vector<char> &propertyData = this->_material->getPropertyData();
        if (propertyData.size() > 0)
        {
            this->_device->vkCmdPushConstants(
                queueCommandBuffer, this->_pipeline->getVKPipelineLayout(),
                VK_SHADER_STAGE_FRAGMENT_BIT, 0, static_cast<uint32_t>(propertyData.size()),
                propertyData.data());
        }
    }

    void GfxRendererInstance::_drawIndexed(VkCommandBuffer queueCommandBuffer)
    {
        // std::cout << "GfxRendererInstance::_drawIndexed()" << std::endl;
        this->_device->vkCmdDrawIndexed(
            queueCommandBuffer,
            this->_mesh->getIndexCount(), // 只绘制3个索引（第一个三角形）
            this->_instanceCount,         // 实例数 （2的话代表绘制2个实例，也就是绘制两次）
            0,                            // 第一个顶点的索引 每个 UI 元素占用 6 个顶点
            0,                            // 第一个实例的索引 从第 0 个实例开始绘制
            0                             // 实例偏移
        );
        BooGfx::drawCount++;
    }

    void GfxRendererInstance::clean()
    {
        this->_material = nullptr;
        this->_mesh = nullptr;
        this->_pipeline = nullptr;
        this->_viewport = nullptr;
        this->_scissor = nullptr;
        this->_instanceCount = 0;
        this->_instanceDatas.clear();
        this->_instanceSkinMatrices.clear();
    }

    void GfxRendererInstance::destroy()
    {
        this->clean();
    }

    GfxRendererInstance::~GfxRendererInstance() {}

    GfxMaterial *GfxRendererInstance::getMaterial() const
    {
        return _material;
    }

    GfxMesh *GfxRendererInstance::getMesh() const
    {
        return _mesh;
    }

} // namespace BooGfx