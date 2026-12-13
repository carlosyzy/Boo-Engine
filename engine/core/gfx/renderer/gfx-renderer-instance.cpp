#include "gfx-renderer-instance.h"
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

namespace BooGfx {
GfxRendererInstance::GfxRendererInstance(GfxDevice *device, GfxRenderer *renderer)
    : _device(device), _renderer(renderer), _mesh(nullptr), _pipeline(nullptr), _viewport(nullptr), _scissor(nullptr),
      _ubo(nullptr) {}
void GfxRendererInstance::init(GfxPipeline *pipeline, GfxMaterial *material, GfxMesh *mesh,
                               const std::array<float, 16> &viewMatrix, const std::array<float, 16> &projMatrix,
                               const std::array<float, 4> &cameraPos, VkViewport *viewport, VkRect2D *scissor) {
    this->_material = material;
    this->_mesh = mesh;
    this->_pipeline = pipeline;
    this->_viewMatrix = viewMatrix;
    this->_projMatrix = projMatrix;
    this->_cameraPos = cameraPos;
    this->_viewport = viewport;
    this->_scissor = scissor;
    this->_instanceCount = 0;
}
// 后续带上每个物体独有的数据
void GfxRendererInstance::addObject(const std::vector<char> &instanceData) {
    this->_instanceDatas.insert(this->_instanceDatas.end(), instanceData.begin(), instanceData.end());
    this->_instanceCount++;
}
void GfxRendererInstance::render(VkCommandBuffer queueCommandBuffer) {
    if (this->_pipeline == nullptr || this->_pipeline->getVKPipeline() == nullptr) {
        return;
    }
    // std::cout << "GfxRendererInstance::render()" << std::endl;
    this->_bindUniformBuffer();
    this->_bindPipeline(queueCommandBuffer);
    this->_stencilTest(queueCommandBuffer);
    this->_setViewportScissor(queueCommandBuffer);
    this->_bindDescriptorSets(queueCommandBuffer);
    this->_bindVertexIndicesBuffers(queueCommandBuffer);
    this->_bindPushConstants(queueCommandBuffer);
    this->_drawIndexed(queueCommandBuffer);
}
void GfxRendererInstance::_bindUniformBuffer() {
    this->_bindUIUniformBuffer();
    // this->_bind3DUniformBuffer();
}
void GfxRendererInstance::_bindUIUniformBuffer() {
    size_t size = (16 + 16 + 1);
    this->_ubo = GfxRendererBuffer::getUBOBuffer(this->_device, size * sizeof(float)); // 视图矩阵+投影矩阵+时间
    this->_ubo->setIsOccupied(true);
    std::vector<float> buffer;
    buffer.reserve(size);
    buffer.insert(buffer.end(), _viewMatrix.begin(), _viewMatrix.end());
    buffer.insert(buffer.end(), _projMatrix.begin(), _projMatrix.end());
    buffer.push_back(1.0); // 替换成你的变量名 // View + Proj + 1个float
    this->_ubo->updateData(buffer.data(), size * sizeof(float));
}
void GfxRendererInstance::_bind3DUniformBuffer() {

}
void GfxRendererInstance::_bindPipeline(VkCommandBuffer queueCommandBuffer) {
    this->_device->vkCmdBindPipeline(queueCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                     this->_pipeline->getVKPipeline());
}
void GfxRendererInstance::_stencilTest(VkCommandBuffer queueCommandBuffer){
    const GfxRendererState &pipelineState = this->_material->getRendererState();
    if (pipelineState.stencilFrontPassOp == GfxRendererStateStencilOp::Increment_Add)
    {
        GfxRendererContext::StencilRef++;
        //std::cout << "stencilTest add：" << GfxRendererContext::StencilRef << std::endl;
        this->_device->vkCmdSetStencilWriteMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF);   // 写入所有位
        this->_device->vkCmdSetStencilReference(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 1);      // 增加和减少每次都是固定值1
        this->_device->vkCmdSetStencilCompareMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        
    }
    else if (pipelineState.stencilFrontPassOp == GfxRendererStateStencilOp::Decrement_Subtract)
    {
        GfxRendererContext::StencilRef--;
        //std::cout << "stencilTest sub：" << GfxRendererContext::StencilRef << std::endl;
        this->_device->vkCmdSetStencilWriteMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF);   // 写入所有位
        this->_device->vkCmdSetStencilReference(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 1);      // 增加和减少每次都是固定值1
        this->_device->vkCmdSetStencilCompareMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        
    }
    else
    {
        //std::cout << "stencilTest：" << GfxRendererContext::StencilRef << std::endl;
        this->_device->vkCmdSetStencilWriteMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0x00);   // 不写入模板（保持遮罩）
        this->_device->vkCmdSetStencilReference(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, GfxRendererContext::StencilRef);
        this->_device->vkCmdSetStencilCompareMask(queueCommandBuffer, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF); // 比较所有位
        
    }
}
void GfxRendererInstance::_setViewportScissor(VkCommandBuffer queueCommandBuffer) {
    this->_device->vkCmdSetViewport(queueCommandBuffer, 0, 1, this->_viewport);
    this->_device->vkCmdSetScissor(queueCommandBuffer, 0, 1, this->_scissor);
}
void GfxRendererInstance::_bindDescriptorSets(VkCommandBuffer queueCommandBuffer) {
    // std::cout << "GfxRendererInstance::_bindDescriptorSets" << std::endl;
    // 后期优化点;创建时绑定描述符集，避免每次渲染都绑定
    // ========================================
    // 1. 获取 Bindless 描述符集
    // ========================================
    VkDescriptorSet descriptor = this->_renderer->getDescriptorSet();
    if (descriptor == VK_NULL_HANDLE) {
        return;
    }
    const std::array<GfxTexture *, 10> &textures = this->_material->getTextures();
    std::array<VkWriteDescriptorSet, 11> descriptorWrites{};
    // 绑定ubo
    VkDescriptorBufferInfo bufferInfo{};
    bufferInfo.buffer = this->_ubo->getBuffer();
    bufferInfo.offset = 0;
    bufferInfo.range = sizeof(float) * (16 + 16 + 1); // 视图矩阵+投影矩阵+全局时间
    descriptorWrites[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    descriptorWrites[0].dstSet = descriptor;
    descriptorWrites[0].dstBinding = 0;
    descriptorWrites[0].dstArrayElement = 0;
    descriptorWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    descriptorWrites[0].descriptorCount = 1;
    descriptorWrites[0].pBufferInfo = &bufferInfo;
    // 绑定采样器
    std::array<VkDescriptorImageInfo, 10> imageInfos;
    GfxTexture *defaultTexture = this->_renderer->getDefaultTexture();
    for (size_t i = 0; i < 10; i++) {
        imageInfos[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        if (textures[i] != nullptr) {
            GfxTexture *texture = textures[i];
            imageInfos[i].imageView = texture->getImageView();
            imageInfos[i].sampler = texture->getSampler();
        } else {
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

    this->_device->vkUpdateDescriptorSets(static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0,
                                          nullptr);
    this->_device->vkCmdBindDescriptorSets(queueCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                           this->_pipeline->getVKPipelineLayout(), 0, 1, &descriptor, 0, nullptr);
}
void GfxRendererInstance::_bindVertexIndicesBuffers(VkCommandBuffer queueCommandBuffer) {
//    // 查看数据
//    float *floatData = reinterpret_cast<float *>(this->_instanceDatas.data());
//    size_t count = this->_instanceDatas.size() / sizeof(float);
//    LOGI("aaaaaaaa %d:", this->_instanceDatas.size());
//    for (size_t i = 0; i < count; ++i) {
//        LOGI("bbb float[%d] data = %f ", i, floatData[i]);
//    }
    GfxBuffer *instanceBuffer = GfxRendererBuffer::getInstanceBuffer(this->_device, this->_instanceDatas.size());
    instanceBuffer->setIsOccupied(true);
    instanceBuffer->updateData(this->_instanceDatas.data(), this->_instanceDatas.size());
    VkDeviceSize offsets[2] = {0, 0};
    VkBuffer vertexBuffer = this->_mesh->getVertexBuffer();
    VkBuffer indexBuffer = this->_mesh->getIndexBuffer();
    VkBuffer vertexBuffers[] = {vertexBuffer, instanceBuffer->getBuffer()}; // 作为顶点缓冲绑定
    this->_device->vkCmdBindVertexBuffers(queueCommandBuffer, 0, 2, vertexBuffers, offsets);
    this->_device->vkCmdBindIndexBuffer(queueCommandBuffer, indexBuffer, 0, VK_INDEX_TYPE_UINT32);
}
void GfxRendererInstance::_bindPushConstants(VkCommandBuffer queueCommandBuffer) {
    const std::vector<char> &propertyData = this->_material->getPropertyData();
    if (propertyData.size() > 0) {
        this->_device->vkCmdPushConstants(queueCommandBuffer, this->_pipeline->getVKPipelineLayout(),
                                          VK_SHADER_STAGE_FRAGMENT_BIT, 0, static_cast<uint32_t>(propertyData.size()),
                                          propertyData.data());
    }
}
void GfxRendererInstance::_drawIndexed(VkCommandBuffer queueCommandBuffer) {
    // std::cout << "GfxRendererInstance::_drawIndexed()" << std::endl;
    this->_device->vkCmdDrawIndexed(queueCommandBuffer,
                                    this->_mesh->getIndexCount(), // 只绘制3个索引（第一个三角形）
                                    this->_instanceCount,         // 实例数 （2的话代表绘制2个实例，也就是绘制两次）
                                    0,                            // 第一个顶点的索引 每个 UI 元素占用 6 个顶点
                                    0,                            // 第一个实例的索引 从第 0 个实例开始绘制
                                    0                             // 实例偏移
    );
    BooGfx::drawCount++;
}

void GfxRendererInstance::clean() {
    this->_material = nullptr;
    this->_mesh = nullptr;
    this->_pipeline = nullptr;
    this->_viewport = nullptr;
    this->_scissor = nullptr;
    this->_instanceCount = 0;
    this->_instanceDatas.clear();
}
void GfxRendererInstance::destroy() { this->clean(); }
GfxRendererInstance::~GfxRendererInstance() {}
}