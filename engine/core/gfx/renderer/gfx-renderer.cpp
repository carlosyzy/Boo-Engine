#include "gfx-renderer.h"
#include "log.h"
#include "../gfx-device.h"
#include "../base/gfx-render-pass.h"
#include "../base/gfx-pipeline.h"
#include "../base/gfx-shader.h"
#include "../base/gfx-mesh.h"
#include "../base/gfx-material.h"
#include "../base/gfx-texture.h"
#include "render-pass/gfx-present-render-pass.h"
#include "render-pass/gfx-rt-render-pass.h"
#include "gfx-renderer-camera.h"
#include "gfx-renderer-buffer.h"
#include "gfx-renderer-struct.h"
#include "gfx-renderer-context.h"
#include "libs/include/stb/stb_image.h"

namespace BooGfx
{
    GfxRenderer::GfxRenderer()
        : _device(nullptr)
    {
    }
    void GfxRenderer::init(GfxDevice *device)
    {
        this->_device = device;
        // Add present render pass
        GfxPresentRenderPass *presentRenderPass = new GfxPresentRenderPass("present", this->_device);
        this->addRenderPass("present", presentRenderPass);
        // Add rt render pass
        GfxRTRenderPass *rtRenderPass = new GfxRTRenderPass("rt", this->_device);
        this->addRenderPass("rt", rtRenderPass);
        // Add default texture
        this->_initDefaultTexture();
        // Add descriptor set layout
        this->_initDescriptorSetLayoutUI();
        this->_initDescriptorSetLayout3D();
        // Add descriptor pool
        this->_initDescriptorPoolUI();
        this->_initDescriptorPool3D();
    }
    void GfxRenderer::_initDefaultTexture()
    {
        int _width = 0;
        int _height = 0;
        int _channels = 0;
        std::vector<uint8_t> _pixelsVector;
        const void *_pixels = stbi_load_from_memory(
            DefaultTexture::TextureDefault_DATA, sizeof(DefaultTexture::TextureDefault_DATA), &_width, &_height, nullptr, STBI_rgb_alpha);
        if (_pixels == nullptr)
        {
            LOGE("[BooGfx:GfxRenderer]::Failed to load TextureAsset from memory");
            return;
        }
        _channels = 4;
        _pixelsVector = std::vector<uint8_t>(
            static_cast<const uint8_t *>(_pixels),
            static_cast<const uint8_t *>(_pixels) + (_width * _height * _channels));
        stbi_image_free((void *)_pixels);
        this->_defaultTexture = new GfxTexture("GfxDefault", this->_device);
        this->_defaultTexture->create(_width, _height, _channels, GfxTextureType::_STATIC, VK_FORMAT_R8G8B8A8_SRGB, &_pixelsVector);
        // GPU 上传完成后释放 CPU 端数据
        _pixelsVector.clear();
        _pixelsVector.shrink_to_fit();
    }
    void GfxRenderer::_initDescriptorSetLayoutUI()
    {
        std::vector<VkDescriptorSetLayoutBinding> bindings;
        // 采样器绑定
        // ========================================
        // 1. Bindless UBO 绑定
        // ========================================
        VkDescriptorSetLayoutBinding uboLayoutBinding{};
        uboLayoutBinding.binding = 0;
        uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uboLayoutBinding.descriptorCount = 1;
        uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        bindings.push_back(uboLayoutBinding);
        // ========================================
        // 2. 绑定预留的4个图片采样
        // ========================================
        for (uint32_t i = 0; i < 4; i++)
        {
            VkDescriptorSetLayoutBinding samplerBinding{};
            samplerBinding.binding = i + 1; // binding 1, 2, 3, 4
            samplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            samplerBinding.descriptorCount = 1;
            samplerBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
            bindings.push_back(samplerBinding);
        }

        VkDescriptorSetLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
        layoutInfo.pBindings = bindings.data();
        VkResult result = this->_device->vkCreateDescriptorSetLayout(&layoutInfo, nullptr, &this->_descriptorSetLayoutUI);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::create descriptor set layout failed");
            return;
        }
    }
    void GfxRenderer::_initDescriptorSetLayout3D()
    {
        std::vector<VkDescriptorSetLayoutBinding> bindings;
        // 采样器绑定
        // ========================================
        // 1. Bindless UBO 绑定
        // ========================================
        VkDescriptorSetLayoutBinding uboLayoutBinding{};
        uboLayoutBinding.binding = 0;
        uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uboLayoutBinding.descriptorCount = 1;
        uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        bindings.push_back(uboLayoutBinding);
        // ========================================
        // 2. SSBO 绑定
        // ========================================
        VkDescriptorSetLayoutBinding ssboLayoutBinding{};
        ssboLayoutBinding.binding = 1;
        ssboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        ssboLayoutBinding.descriptorCount = 1;
        ssboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        bindings.push_back(ssboLayoutBinding);
        // ========================================
        // 3. 绑定预留的10个图片采样
        // ========================================
        for (uint32_t i = 0; i < 10; i++)
        {
            VkDescriptorSetLayoutBinding samplerBinding{};
            samplerBinding.binding = i + 2; // binding 1, 2, 3, 4,5,6,7,8,9,10,11
            samplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            samplerBinding.descriptorCount = 1;
            samplerBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
            bindings.push_back(samplerBinding);
        }
        VkDescriptorSetLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
        layoutInfo.pBindings = bindings.data();
        VkResult result = this->_device->vkCreateDescriptorSetLayout(&layoutInfo, nullptr, &this->_descriptorSetLayout3D);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::create descriptor set layout failed");
            return;
        }
    }
    void GfxRenderer::_initDescriptorPoolUI()
    {
        const uint32_t MAX_INSTANCES = 2048; // 最大实例数
        // 1. 定义池中每种描述符类型的数量
        std::vector<VkDescriptorPoolSize> poolSizes;
        // UBO：1个
        VkDescriptorPoolSize uboPoolSize{};
        uboPoolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uboPoolSize.descriptorCount = MAX_INSTANCES;
        poolSizes.push_back(uboPoolSize);
        // 纹理
        VkDescriptorPoolSize texturePoolSize{};
        texturePoolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        texturePoolSize.descriptorCount = MAX_INSTANCES * 4; // 与布局中的 descriptorCount 一致
        poolSizes.push_back(texturePoolSize);

        // 2. 创建描述符池
        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolInfo.pPoolSizes = poolSizes.data();
        poolInfo.maxSets = MAX_INSTANCES + 3; // 只分配一个描述符集

        VkResult result = this->_device->vkCreateDescriptorPool(&poolInfo, nullptr, &this->_descriptorPoolUI);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::create descriptor pool failed");
            return;
        }
    }
    void GfxRenderer::_initDescriptorPool3D()
    {
        const uint32_t MAX_INSTANCES = 2048; // 最大实例数
        // 1. 定义池中每种描述符类型的数量
        std::vector<VkDescriptorPoolSize> poolSizes;
        // UBO：1个
        VkDescriptorPoolSize uboPoolSize{};
        uboPoolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        uboPoolSize.descriptorCount = MAX_INSTANCES;
        poolSizes.push_back(uboPoolSize);
        // SSBO：1个
        VkDescriptorPoolSize ssboPoolSize{};
        ssboPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        ssboPoolSize.descriptorCount = MAX_INSTANCES;
        poolSizes.push_back(ssboPoolSize);
        // 纹理 ：11个
        VkDescriptorPoolSize texturePoolSize{};
        texturePoolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        texturePoolSize.descriptorCount = MAX_INSTANCES * 11; // 与布局中的 descriptorCount 一致
        poolSizes.push_back(texturePoolSize);

        // 2. 创建描述符池
        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolInfo.pPoolSizes = poolSizes.data();
        poolInfo.maxSets = MAX_INSTANCES + 4; // 只分配一个描述符集

        VkResult result = this->_device->vkCreateDescriptorPool(&poolInfo, nullptr, &this->_descriptorPool3D);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::create descriptor pool failed");
            return;
        }
    }

    void GfxRenderer::frameRendererBefore()
    {
        GfxRendererContext::StencilRef = 0;
        this->_destroyCache();
        this->_clearCache();
        for (auto &[id, camera] : this->_renderCameras)
        {
            camera->frameRendererBefore();
        }
    }

    void GfxRenderer::frameRenderer(const uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers)
    {
        std::vector<GfxRendererCamera *> sortedCameras;
        sortedCameras.reserve(this->_renderCameras.size());
        for (auto &[id, camera] : this->_renderCameras)
        {
            sortedCameras.push_back(camera);
        }
        std::sort(sortedCameras.begin(), sortedCameras.end(), [](GfxRendererCamera *a, GfxRendererCamera *b)
                  { return a->getPriority() < b->getPriority(); });
        for (auto camera : sortedCameras)
        {
            camera->render(imageIndex, commandBuffers);
        }
    }
    void GfxRenderer::frameRendererAfter()
    {
        for (auto &[id, camera] : this->_renderCameras)
        {
            camera->frameRendererAfter();
        }
    }
    void GfxRenderer::cleanSwapChain()
    {
        LOGI("[BooGfx:GfxRenderer]::cleanSwapChain");
        // camera
        for (auto &[id, camera] : this->_renderCameras)
        {
            camera->cleanSwapChain();
        }
        for (auto &[name, pass] : this->_renderPasses)
        {
            pass->clean();
        }
    }
    void GfxRenderer::resetSwapChain()
    {
        LOGI("[BooGfx:GfxRenderer]::resetSwapChain");
        // pass
        for (auto &[name, pass] : this->_renderPasses)
        {
            pass->create();
        }
        // camera
        for (auto &[id, camera] : this->_renderCameras)
        {
            camera->resetSwapChain();
        }
        for (auto &[name, pipeline] : this->_renderPipelines)
        {
            this->_destroyCachePipelines.push_back(pipeline);
        }
        this->_renderPipelines.clear();
    }
    GfxTexture *GfxRenderer::getDefaultTexture()
    {
        return this->_defaultTexture;
    }
    GfxRenderPass *GfxRenderer::getRenderPass(std::string renderPassId)
    {
        auto it = this->_renderPasses.find(renderPassId);
        if (it != this->_renderPasses.end())
        {
            return it->second;
        }
        return nullptr;
    }
    GfxPipeline *GfxRenderer::getPipeline(const GfxRendererState &pipelineState, const std::string passName)
    {
        const std::string &pipelineName = pipelineState.generateKey();
        // std::string uuid = passName + "_" + pipelineName;
        std::string uuid;
        uuid.reserve(passName.size() + 1 + pipelineName.size());
        uuid.append(passName).push_back('_');
        uuid.append(pipelineName);
        auto it = this->_renderPipelines.find(uuid);
        if (it != this->_renderPipelines.end())
        {
            return it->second;
        }
        // 创建pipeline
        GfxRenderPass *pass = this->getRenderPass(passName);
        if (pass == nullptr)
        {
            LOGE("[BooGfx:GfxRenderer]::Render pass '%s' not found", passName.c_str());
            return nullptr;
        }
        std::string vert = pipelineState.vert;
        std::string frag = pipelineState.frag;

        GfxShader *vertShader = this->getShader(vert);
        GfxShader *fragShader = this->getShader(frag);
        if (vertShader == nullptr || fragShader == nullptr)
        {
            LOGE("[BooGfx:GfxRenderer]::Vertex or fragment shader '%s' or '%s' not found", pipelineState.layer == GfxRendererLayer::_UI ? "UI" : "3D", vert.c_str(), frag.c_str());
            return nullptr;
        }
        GfxPipeline *pipeline = new GfxPipeline(this->_device);
        if (pipelineState.layer == GfxRendererLayer::_UI)
        {
            pipeline->create(pass, vertShader, fragShader, this->_descriptorSetLayoutUI, pipelineState);
        }
        else
        {
            pipeline->create(pass, vertShader, fragShader, this->_descriptorSetLayout3D, pipelineState);
        }
        if (!pipeline->getIsValid())
        {
            LOGE("[BooGfx:GfxRenderer]::Failed to create graphics pipeline");
            delete pipeline;
            pipeline = nullptr;
            return nullptr;
        }
        this->_renderPipelines[uuid] = pipeline;
        return pipeline;
    }
    GfxShader *GfxRenderer::getShader(const std::string &uuid)
    {
        auto it = this->_renderShaders.find(uuid);
        if (it != this->_renderShaders.end())
        {
            return it->second;
        }
        return nullptr;
    }
    VkDescriptorSet GfxRenderer::getDescriptorSetUI()
    {
        for (auto &descriptorSet : this->_descriptorSetsUI)
        {
            if (!descriptorSet.isOccupied)
            {
                descriptorSet.isOccupied = true;
                return descriptorSet.descriptor;
            }
        }
        // 没有可用的符集，创建新的
        VkDescriptorSet descriptor = VK_NULL_HANDLE;
        if (this->_descriptorSetsUI.size() > 2048)
        {
            return descriptor;
        }
        VkDescriptorSetAllocateInfo allocInfo{};
        std::vector<VkDescriptorSetLayout> layouts(1, this->_descriptorSetLayoutUI);
        allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocInfo.descriptorPool = this->_descriptorPoolUI;
        allocInfo.descriptorSetCount = 1;
        allocInfo.pSetLayouts = layouts.data();
        VkResult result = this->_device->vkAllocateDescriptorSets(&allocInfo, &descriptor);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::Failed to allocate descriptor set");
            return VK_NULL_HANDLE;
        }
        this->_descriptorSetsUI.push_back({descriptor, true});
        return descriptor;
    }
    VkDescriptorSet GfxRenderer::getDescriptorSet3D()
    {
        for (auto &descriptorSet : this->_descriptorSets3D)
        {
            if (!descriptorSet.isOccupied)
            {
                descriptorSet.isOccupied = true;
                return descriptorSet.descriptor;
            }
        }
        // 没有可用的符集，创建新的
        VkDescriptorSet descriptor = VK_NULL_HANDLE;
        if (this->_descriptorSets3D.size() > 2048)
        {
            return descriptor;
        }
        VkDescriptorSetAllocateInfo allocInfo{};
        std::vector<VkDescriptorSetLayout> layouts(1, this->_descriptorSetLayout3D);
        allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocInfo.descriptorPool = this->_descriptorPool3D;
        allocInfo.descriptorSetCount = 1;
        allocInfo.pSetLayouts = layouts.data();
        VkResult result = this->_device->vkAllocateDescriptorSets(&allocInfo, &descriptor);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderer]::Failed to allocate descriptor set");
            return VK_NULL_HANDLE;
        }
        this->_descriptorSets3D.push_back({descriptor, true});
        return descriptor;
    }

    void GfxRenderer::_clearCache()
    {
        // 当前帧开始前,先情况上一帧标记的需要情况的
        GfxRendererBuffer::clearUBOBuffers();
        GfxRendererBuffer::clearInstanceBuffers();
        GfxRendererBuffer::clearSSBOBuffers();
        // 清除所有描述符集占用标记
        for (auto &descriptorSet : this->_descriptorSetsUI)
        {
            descriptorSet.isOccupied = false;
        }
        for (auto &descriptorSet : this->_descriptorSets3D)
        {
            descriptorSet.isOccupied = false;
        }
    }
    void GfxRenderer::_destroyCache()
    {
        // 清除销毁相机
        for (auto camera : this->_destroyCacheCameras)
        {
            camera->destroy();
            delete camera;
            camera = nullptr;
        }
        this->_destroyCacheCameras.clear();
        // 清除销毁pipeline
        for (auto pipeline : this->_destroyCachePipelines)
        {
            pipeline->destroy();
            delete pipeline;
            pipeline = nullptr;
        }
        this->_destroyCachePipelines.clear();
        // 清除销毁shader
        for (auto shader : this->_destroyCacheShaders)
        {
            shader->destroy();
            delete shader;
            shader = nullptr;
        }
        this->_destroyCacheShaders.clear();
        // 清除销毁网格
        for (auto mesh : this->_destroyCacheMeshes)
        {
            mesh->destroy();
            delete mesh;
            mesh = nullptr;
        }
        this->_destroyCacheMeshes.clear();
        // 清除销毁材质
        for (auto material : this->_destroyCacheMaterials)
        {
            material->destroy();
            delete material;
            material = nullptr;
        }
        this->_destroyCacheMaterials.clear();
        // 清除销毁渲染纹理
        for (auto texture : this->_destroyCacheTextures)
        {
            texture->destroy();
            delete texture;
            texture = nullptr;
        }
        this->_destroyCacheTextures.clear();
    }

    void GfxRenderer::addRenderPass(std::string renderPassId, GfxRenderPass *renderPass)
    {
        if (renderPass == nullptr)
        {
            LOGE("[BooGfx:GfxRenderer]::Render pass pointer is null");
            return;
        }
        if (this->_renderPasses.find(renderPassId) == this->_renderPasses.end())
        {
            this->_renderPasses[renderPassId] = renderPass;
        }
        else
        {
            LOGW("[BooGfx:GfxRenderer]::Render pass '%s' already exists", renderPassId.c_str());
        }
    }
    GfxRendererCamera *GfxRenderer::createRendererCamera(std::string renderId, std::string passName)
    {
        if (this->_device->getSwapchainKHR() == VK_NULL_HANDLE)
        {
            LOGE("[BooGfx:GfxRenderer]::Renderer swapchain is null, cannot create camera:%s", passName.c_str());
            return nullptr;
        }
        if (renderId.empty() || passName.empty())
        {
            return nullptr;
        }
        if (this->_renderCameras.find(renderId) != this->_renderCameras.end())
        {
            LOGW("[BooGfx:GfxRenderer]::Renderer camera '%s' already exists", renderId.c_str());
            return nullptr;
        }
        auto it = this->_renderPasses.find(passName);
        if (it == this->_renderPasses.end())
        {
            LOGW("[BooGfx:GfxRenderer]::Render pass '%s' not found", passName.c_str());
            return nullptr;
        }
        GfxRenderPass *pass = it->second;
        GfxRendererCamera *camera = new GfxRendererCamera(renderId, this->_device, this, pass);
        camera->init();
        this->_renderCameras[renderId] = camera;
        return camera;
    }
    GfxRendererCamera *GfxRenderer::createRendererCameraRT(std::string renderId, std::string passName, int width, int height)
    {
        if (this->_device->getSwapchainKHR() == VK_NULL_HANDLE)
        {
            LOGE("[BooGfx:GfxRenderer]::Renderer swapchain is null, cannot create camera rt");
            return nullptr;
        }
        if (renderId.empty() || passName.empty())
        {
            return nullptr;
        }
        if (this->_renderCameras.find(renderId) != this->_renderCameras.end())
        {
            LOGW("[BooGfx:GfxRenderer]::Renderer camera '%s' already exists", renderId.c_str());
            return nullptr;
        }
        auto it = this->_renderPasses.find(passName);
        if (it == this->_renderPasses.end())
        {
            LOGW("[BooGfx:GfxRenderer]::Render pass '%s' not found", passName.c_str());
            return nullptr;
        }
        GfxRenderPass *pass = it->second;
        GfxRendererCamera *camera = new GfxRendererCamera(renderId, this->_device, this, pass, width, height);
        camera->init();
        this->_renderCameras[renderId] = camera;
        return camera;
    }

    void GfxRenderer::updateRendererCamera(GfxRendererCamera *camera, const std::array<float, 16> &viewMatrix, const std::array<float, 16> &projMatrix, std::array<float, 4> &cameraPos)
    {
        if (camera != nullptr)
        {
            camera->updateRendererTarget(viewMatrix, projMatrix, cameraPos);
        }
    }
    void GfxRenderer::submitRendererCameraObject(GfxRendererCamera *camera, GfxMaterial *material, GfxMesh *mesh)
    {
        if (camera != nullptr)
        {
            camera->submitRendererTargetObject(material, mesh);
        }
    }
    void GfxRenderer::updateRendererCameraPriority(std::string renderId, int priority)
    {
        auto it = this->_renderCameras.find(renderId);
        if (it != this->_renderCameras.end() && it->second != nullptr)
        {
            it->second->setPriority(priority);
        }
    }
    void GfxRenderer::destroyRendererCamera(std::string renderId)
    {
        auto it = this->_renderCameras.find(renderId);
        if (it != this->_renderCameras.end())
        {
            if (it->second != nullptr)
            {
                this->_destroyCacheCameras.push_back(it->second);
            }
            this->_renderCameras.erase(renderId);
        }
    }

    GfxShader *GfxRenderer::createGlslShader(const std::string &uuid, const GfxShaderType shaderType, const std::string &data)
    {
        /*if (uuid.empty())
        {
            return nullptr;
        }
        if (data.empty())
        {
            return nullptr;
        }
        if (this->_renderShaders.find(uuid) != this->_renderShaders.end())
        {
            return nullptr;
        }
        std::vector<uint32_t> spirvCode = GfxShader::compileShaderGlslToSpirv(shaderType, uuid, data, {});
        return this->createSpirvShader(uuid, spirvCode);*/
        return nullptr;
    }
    GfxShader *GfxRenderer::createSpirvShader(const std::string &uuid, const std::vector<uint32_t> &data)
    {
        if (uuid.empty())
        {
            return nullptr;
        }
        if (data.empty())
        {
            return nullptr;
        }
        if (this->_renderShaders.find(uuid) != this->_renderShaders.end())
        {
            return nullptr;
        }
        GfxShader *shader = new GfxShader(uuid, this->_device);
        shader->createShaderModule(data);
        this->_renderShaders[uuid] = shader;
        return shader;
    }

    void GfxRenderer::destroyShader(GfxShader *shader)
    {
        if (shader == nullptr)
        {
            return;
        }
        if (this->_renderShaders.find(shader->getUuid()) != this->_renderShaders.end())
        {
            // 加入销毁队列
            GfxShader *_shader = this->_renderShaders[shader->getUuid()];
            this->_destroyCacheShaders.push_back(_shader);
            this->_renderShaders.erase(_shader->getUuid());
        }
    }
    GfxMesh *GfxRenderer::createMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        if (this->_renderMeshes.find(meshUuid) == this->_renderMeshes.end())
        {
            GfxMesh *mesh = new GfxMesh(meshUuid, this->_device);
            mesh->createMesh(meshType, vertices, indices);
            this->_renderMeshes[meshUuid] = mesh;
        }
        return this->_renderMeshes[meshUuid];
    }
    GfxMesh *GfxRenderer::createUIMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        if (this->_renderMeshes.find(meshUuid) == this->_renderMeshes.end())
        {
            GfxMesh *mesh = new GfxMesh(meshUuid, this->_device);
            mesh->createUIMesh(meshType, vertices, indices);
            this->_renderMeshes[meshUuid] = mesh;
        }
        return this->_renderMeshes[meshUuid];
    }

    void GfxRenderer::destroyMesh(GfxMesh *mesh)
    {
        if (mesh == nullptr)
        {
            return;
        }
        if (this->_renderMeshes.find(mesh->getUuid()) != this->_renderMeshes.end())
        {
            // 加入销毁队列
            GfxMesh *_mesh = this->_renderMeshes[mesh->getUuid()];
            this->_destroyCacheMeshes.push_back(_mesh);
            this->_renderMeshes.erase(_mesh->getUuid());
        }
    }
    GfxMaterial *GfxRenderer::createMaterial(const std::string &materialUuid, const GfxRendererLayer layer) // const GfxRendererType type, const std::string &vert, const std::string &frag
    {
        if (materialUuid.empty())
        {
            return nullptr;
        }
        if (this->_renderMaterials.find(materialUuid) == this->_renderMaterials.end())
        {
            GfxMaterial *material = new GfxMaterial(materialUuid, this->_device);
            material->create(layer); //, type vert, frag
            this->_renderMaterials[materialUuid] = material;
        }
        return this->_renderMaterials[materialUuid];
    }
    void GfxRenderer::destroyMaterial(GfxMaterial *material)
    {
        if (material == nullptr)
        {
            return;
        }
        if (this->_renderMaterials.find(material->getUuid()) != this->_renderMaterials.end())
        {
            // 加入销毁队列
            GfxMaterial *_material = this->_renderMaterials[material->getUuid()];
            this->_destroyCacheMaterials.push_back(_material);
            this->_renderMaterials.erase(_material->getUuid());
        }
    }
    GfxTexture *GfxRenderer::createTexture(const std::string &uuid, uint32_t width, uint32_t height, uint32_t channels, const GfxTextureType textureType, const std::vector<uint8_t> *pixels, GfxTextureFormat format)
    {
        if (uuid.empty())
        {
            return nullptr;
        }
        if (this->_renderTextures.find(uuid) == this->_renderTextures.end())
        {
            VkFormat _format = VK_FORMAT_R8G8B8A8_UNORM;
            if (format == GfxTextureFormat::R8G8B8A8_SRGB)
            {
                _format = VK_FORMAT_R8G8B8A8_SRGB;
            }
            else if (format == GfxTextureFormat::R8G8B8A8_UNORM)
            {
                _format = VK_FORMAT_R8G8B8A8_UNORM;
            }
            else if (format == GfxTextureFormat::R8_UNORM)
            {
                _format = VK_FORMAT_R8_UNORM;
            }
            GfxTexture *texture = new GfxTexture(uuid, this->_device);
            texture->create(width, height, channels, textureType, _format, pixels);
            this->addTexture(uuid, texture);
        }
        return this->_renderTextures[uuid];
    }
    void GfxRenderer::addTexture(const std::string &uuid, GfxTexture *texture)
    {
        if (uuid.empty() || !texture)
        {
            return;
        }
        if (this->_renderTextures.find(uuid) == this->_renderTextures.end())
        {
            this->_renderTextures[uuid] = texture;
        }
    }
    /**
     * @brief 销毁纹理
     * @param texture 纹理
     */
    void GfxRenderer::destroyTexture(GfxTexture *texture)
    {
        if (texture == nullptr)
        {
            return;
        }
        if (this->_renderTextures.find(texture->getUuid()) != this->_renderTextures.end())
        {
            // 加入销毁队列
            GfxTexture *_texture = this->_renderTextures[texture->getUuid()];
            this->_destroyCacheTextures.push_back(_texture);
            this->_renderTextures.erase(_texture->getUuid());
        }
    }
    /**
     * @brief 创建网格
     */
    GfxRenderer::~GfxRenderer()
    {
    }
} // namespace BooGfx