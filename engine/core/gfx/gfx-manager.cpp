#include "gfx-manager.h"
#include "log.h"
#include "gfx.h"
#include "core/platforms/windows/windows.h"
#include "core/platforms/android/android.h"
#include "core/platforms/macos/macos.h"
#include "core/platforms/harmonyos/harmonyos.h"

#include "./gfx-device.h"
#include "./base/gfx-material.h"
#include "./base/gfx-mesh.h"
#include "./base/gfx-shader.h"
#include "./base/gfx-texture.h"
#include "./base/gfx-render-texture.h"
#include "./renderer/gfx-renderer-context.h"
#include "./renderer/gfx-renderer.h"
namespace BooGfx
{
    GfxManager::GfxManager()
    {
        LOGI("[BooGfx:GfxManager]::Initialize graphics manager");
        this->_device = new GfxDevice();
        this->_renderer = new GfxRenderer();
    }
    GfxManager::~GfxManager()
    {
    }
    GfxManager *GfxManager::getInstance()
    {
        static GfxManager _instance;
        return &_instance;
    }
    void GfxManager::init(PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr, VkInstance vkInstance)
    {
        this->_device->init(vkGetInstanceProcAddr, vkInstance);
        this->_renderer->init(this->_device);
    }
    void GfxManager::setSurface(VkSurfaceKHR surface, int width, int height)
    {
        this->_cleanSwapChain();
        this->_device->setSurface(surface, width, height);
        this->_resetSwapChain();
    }
    void GfxManager::destroySurface()
    {
        this->_cleanSwapChain();
        this->_device->destroySurface();
    }

    void GfxManager::resize(int width, int height)
    {
        LOGI("[BooGfx:GfxManager]::resize width:%d,height:%d", width, height);
        this->_device->resize(width, height);
        if (width == 0 || height == 0)
        {
            this->_cleanSwapChain();
        }
    }
    void GfxManager::_cleanSwapChain()
    {
        LOGI("[BooGfx:GfxManager]::_cleanSwapChain");
        this->_device->waitDeviceIdle();
        this->_renderer->cleanSwapChain();
        this->_device->cleanSwapChain();
        this->_isResetSwapChain = true;
    }
    void GfxManager::_resetSwapChain()
    {
        if (!this->_isResetSwapChain)
        {
            return;
        }
        bool isReady = this->_device->getSurfaceViewReady();
        if (!isReady)
        {
            LOGE("[BooGfx:GfxManager]::Failed to resetSwapChain , view size is not ready");
            return;
        }
        LOGI("[BooGfx:GfxManager]::resetSwapChain");
        this->_isResetSwapChain = false;
        this->_device->waitDeviceIdle();
        this->_device->resetSwapChain();
        this->_renderer->resetSwapChain();
    }
    void GfxManager::update(float dt)
    {
        GfxRendererContext::time += dt;
        BooGfx::drawCount = 0;

        this->_resetSwapChain();
        bool isReady = this->_device->getSwapchainKHRReady();
        if (!isReady)
        {
            LOGE("[BooGfx:GfxManager]::Failed to renderer , SwapchainKHR is not ready");
            return;
        }
        // 等待上一个currentFrame完成渲染
        // LOGI("[BooGfx:GfxManager]::Frame update started");
        this->_device->waitDeviceIdle();  //零时解决方案，后续需要优化为使用Fence
        this->_device->frameFencesPrepare();
        uint32_t imageIndex = 0; // 初始化
        VkResult result1 = this->_device->frameAcquireNextImage(&imageIndex);
        if (result1 != VK_SUCCESS)
        {
            if (result1 == VK_ERROR_OUT_OF_DATE_KHR)
            {
                LOGW("[BooGfx:GfxManager]::Failed to acquire next image, resetting swap chain");
                this->_cleanSwapChain();
                return;
            }
            else if (result1 == VK_SUBOPTIMAL_KHR)
            {
                // LOGW("[BooGfx:GfxManager]::Failed to acquire next image, recreation (VkResult %d)", result1);
            }
        }
        // LOGI("[BooGfx:GfxManager]::Image acquired, waiting for sync");
        this->_device->frameWaitImageInUse(imageIndex);
        this->_renderer->frameRendererBefore();
        std::vector<VkCommandBuffer> commandBuffers;
        this->_renderer->frameRenderer(imageIndex, commandBuffers);
        this->_device->frameSubmitCommands(imageIndex, commandBuffers);
        // LOGI("[BooGfx:GfxManager]::Commands submitted, presenting frame");
        VkResult result2 = this->_device->framePresentFrame(imageIndex);
        if (result2 != VK_SUCCESS)
        {
            if (result2 == VK_ERROR_OUT_OF_DATE_KHR)
            {
                LOGW("[BooGfx:GfxManager]::Swap chain requires recreation (VkResult %d)", result2);
                this->_cleanSwapChain();
                return;
            }
            else if (result2 == VK_SUBOPTIMAL_KHR)
            {
                // LOGW("[BooGfx:GfxManager]::Swap chain requires recreation (VkResult %d)", result2);
            }
        }
        this->_renderer->frameRendererAfter();
        this->_device->frameFencesComplete();
    }

    GfxRendererCamera *GfxManager::createRendererCamera(std::string cameraId, std::string passName)
    {
        return this->_renderer->createRendererCamera(cameraId, passName);
    }
    /**
     * @brief 创建渲染相机RT 用于渲染到纹理
     * @param cameraId 渲染相机ID
     * @param passName 渲染Pass名称
     */
    GfxRendererCamera *GfxManager::createRendererCameraRT(std::string cameraId, std::string passName, int width, int height)
    {
        return this->_renderer->createRendererCameraRT(cameraId, passName, width, height);
    }
    void GfxManager::updateRendererCamera(GfxRendererCamera *camera,
                                          const std::array<float, 16> &viewMatrix,
                                          const std::array<float, 16> &projMatrix,
                                          std::array<float, 4> &cameraPos)
    {
        this->_renderer->updateRendererCamera(camera, viewMatrix, projMatrix, cameraPos);
    }
    void GfxManager::submitRendererCameraObject(GfxRendererCamera *camera, GfxMaterial *material, GfxMesh *mesh)
    {
        this->_renderer->submitRendererCameraObject(camera, material, mesh);
    }
    /**
     * @brief 更新渲染相机优先级
     * @param cameraId 渲染相机ID
     * @param priority 优先级
     */
    void GfxManager::updateRendererCameraPriority(std::string cameraId, int priority)
    {
        this->_renderer->updateRendererCameraPriority(cameraId, priority);
    }
    /**
     * @brief 销毁渲染相机
     * @param cameraId 渲染相机ID
     */
    void GfxManager::destroyRendererCamera(std::string cameraId)
    {
        this->_renderer->destroyRendererCamera(cameraId);
    }

    GfxShader *GfxManager::createGlslShader(const std::string &shaderUuid, const GfxShaderType shaderType, const std::string &data)
    {
        return this->_renderer->createGlslShader(shaderUuid, shaderType, data);
    }
    GfxShader *GfxManager::createSpirvShader(const std::string &shaderUuid, const std::vector<uint32_t> &data)
    {
        return this->_renderer->createSpirvShader(shaderUuid, data);
    }
    void GfxManager::destroyShader(GfxShader *shader)
    {
        this->_renderer->destroyShader(shader);
    }
    GfxMesh *GfxManager::createMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        return this->_renderer->createMesh(meshUuid, meshType, vertices, indices);
    }
    GfxMesh *GfxManager::createUIMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        return this->_renderer->createUIMesh(meshUuid, meshType, vertices, indices);
    }
    void GfxManager::destroyMesh(GfxMesh *mesh)
    {
        this->_renderer->destroyMesh(mesh);
    }
    GfxMaterial *GfxManager::createMaterial(const std::string &materialUuid, const GfxRendererLayer layer) //, const GfxRendererType type, const std::string& vert, const std::string& frag
    {
        return this->_renderer->createMaterial(materialUuid, layer); //, type, vert, frag
    }
    void GfxManager::destroyMaterial(GfxMaterial *material)
    {
        this->_renderer->destroyMaterial(material);
    }
    GfxTexture *GfxManager::createTexture(const std::string &textureUuid, uint32_t width, uint32_t height, uint32_t channels, const GfxTextureType textureType, const std::vector<uint8_t> *pixels, const GfxTextureFormat format)
    {
        return this->_renderer->createTexture(textureUuid, width, height, channels, textureType, pixels, format);
    }
    void GfxManager::destroyTexture(GfxTexture *texture)
    {
        this->_renderer->destroyTexture(texture);
    }
    void GfxManager::destroy()
    {
        // this->_renderer->destroy();
        // this->_device->destroy();
        // this->_instance->destroy();
    }
} // namespace BooGfx