#include "gfx-device.h"
#include "core/platforms/android/android.h"
#include "core/platforms/harmonyos/harmonyos.h"
#include "core/platforms/macos/macos.h"
#include "core/platforms/windows/windows.h"
#include "log.h"
#include "renderer/gfx-renderer-context.h"

namespace BooGfx
{
#define VK_VALIDATION_LAYER_ENABLE 0
    std::vector<const char *> ValidationLayers = {"VK_LAYER_KHRONOS_validation"};

    std::vector<const char *> DeviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME, // 交换链扩展
    };
    const uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    GfxDevice::GfxDevice()
    {
        this->_viewWidth = 0;
        this->_viewHeight = 0;
        this->_currentFrame = 0;
        this->_errorCode = GFX_DEVICE_ERROR_NONE;
        this->_vkinstance = VK_NULL_HANDLE;
        this->_surface = VK_NULL_HANDLE;
        this->_physicalDevice = VK_NULL_HANDLE;
        this->_vkdevice = VK_NULL_HANDLE;
        this->_presentQueue = VK_NULL_HANDLE;
        this->_graphicsQueue = VK_NULL_HANDLE;
        this->_commandPool = VK_NULL_HANDLE;
        this->_swapChainImageFormat = VK_FORMAT_UNDEFINED;
        this->_swapChainExtent = {0, 0};
        this->_swapChain = VK_NULL_HANDLE;
    }
    void GfxDevice::init(PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr,
                         VkInstance vkInstance)
    {
        this->_vkGetInstanceProcAddr = vkGetInstanceProcAddr;
        this->_vkinstance = vkInstance;
        this->_errorCode = GFX_DEVICE_ERROR_NONE;
        this->_initVersion();
        this->_vulkanInitInstance();
        this->_initPhysicalDevice();
        this->_initDeviceLimits();
        this->_createLogicalDevice();
        this->_createCommandPool();
    }
    void GfxDevice::_initDeviceLimits()
    {
        GfxRendererContext::maxStorageBufferRange = 0;
        if (this->_errorCode == GFX_DEVICE_ERROR_NONE &&
            this->_physicalDevice != VK_NULL_HANDLE)
        {
            auto getProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
                _vkGetInstanceProcAddr(_vkinstance, "vkGetPhysicalDeviceProperties"));
            VkPhysicalDeviceProperties properties{};
            getProperties(_physicalDevice, &properties);
            GfxRendererContext::maxStorageBufferRange =
                properties.limits.maxStorageBufferRange;
        }
    }

    void GfxDevice::_initVersion()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        uint32_t version;
        this->_vkEnumerateInstanceVersion =
            (PFN_vkEnumerateInstanceVersion)this->_vkGetInstanceProcAddr(
                VK_NULL_HANDLE, "vkEnumerateInstanceVersion");
        if (this->_vkEnumerateInstanceVersion == nullptr)
        {
            // 返回 Vulkan 1.0 版本号
            // VK_API_VERSION_1_0 通常在 vulkan.h 中定义为 VK_MAKE_VERSION(1, 0, 0)
            version = VK_API_VERSION_1_0;
        }
        // 3. 函数存在，调用获取实际支持的版本
        uint32_t apiVersion = 0;
        VkResult result = this->_vkEnumerateInstanceVersion(&apiVersion);
        if (result != VK_SUCCESS)
        {
            // 失败时回退到 1.0
            version = VK_API_VERSION_1_0;
        }
        else
        {
            version = apiVersion;
        }
        uint32_t major = VK_VERSION_MAJOR(version);
        uint32_t minor = VK_VERSION_MINOR(version);
        uint32_t patch = VK_VERSION_PATCH(version);
        LOGI("[BooGfx:GfxDevice]::Vulkan version: %d.%d.%d", major, minor, patch);
        if (major < 1 || (major == 1 && minor < 1))
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_DRIVER_VERSION;
            LOGE("[BooGfx:GfxDevice]::Vulkan driver version is too old (requires >= "
                 "1.2)");
        }
    }

    void GfxDevice::_vulkanInitInstance()
    {
        if (this->_vkGetInstanceProcAddr == nullptr)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_LIB;
            LOGE("[BooGfx:GfxDevice]::Failed to get vkGetInstanceProcAddr function "
                 "pointer");
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Creating Vulkan instance5");
        this->_vkGetDeviceProcAddr =
            (PFN_vkGetDeviceProcAddr)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkGetDeviceProcAddr");
        this->_vkEnumeratePhysicalDevices =
            (PFN_vkEnumeratePhysicalDevices)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkEnumeratePhysicalDevices");
        this->_vkEnumerateDeviceExtensionProperties =
            (PFN_vkEnumerateDeviceExtensionProperties)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkEnumerateDeviceExtensionProperties");
        this->_vkCreateDevice = (PFN_vkCreateDevice)this->_vkGetInstanceProcAddr(
            this->_vkinstance, "vkCreateDevice");
        this->_vkGetPhysicalDeviceQueueFamilyProperties =
            (PFN_vkGetPhysicalDeviceQueueFamilyProperties)this
                ->_vkGetInstanceProcAddr(this->_vkinstance,
                                         "vkGetPhysicalDeviceQueueFamilyProperties");
        this->_vkGetPhysicalDeviceSurfaceSupportKHR =
            (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkGetPhysicalDeviceSurfaceSupportKHR");
        this->_vkGetPhysicalDeviceSurfaceCapabilitiesKHR =
            (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)this
                ->_vkGetInstanceProcAddr(this->_vkinstance,
                                         "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
        this->_vkGetPhysicalDeviceSurfaceFormatsKHR =
            (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkGetPhysicalDeviceSurfaceFormatsKHR");
        this->_vkGetPhysicalDeviceSurfacePresentModesKHR =
            (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)this
                ->_vkGetInstanceProcAddr(this->_vkinstance,
                                         "vkGetPhysicalDeviceSurfacePresentModesKHR");
        this->_vkGetPhysicalDeviceMemoryProperties =
            (PFN_vkGetPhysicalDeviceMemoryProperties)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkGetPhysicalDeviceMemoryProperties");
        this->_vkDestroySurfaceKHR =
            (PFN_vkDestroySurfaceKHR)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkDestroySurfaceKHR");
#if defined(BOO_PLATFORM_HARMONYOS)
        this->_vkCreateSurfaceOHOS =
            (PFN_vkCreateSurfaceOHOS)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkCreateSurfaceOHOS");
#elif defined(BOO_PLATFORM_ANDROID)
        this->_vkCreateAndroidSurfaceKHR =
            (PFN_vkCreateAndroidSurfaceKHR)this->_vkGetInstanceProcAddr(
                this->_vkinstance, "vkCreateAndroidSurfaceKHR");
#endif
    }

    void GfxDevice::setSurface(VkSurfaceKHR surface, int width, int height)
    {
        this->_viewWidth = width;
        this->_viewHeight = height;
        this->_surface = surface;
        QueueFamilyIndices indices = this->_findQueueFamilies(this->_physicalDevice);
        this->vkGetDeviceQueue(indices.presentFamily, 0, &this->_presentQueue);
    }

    void GfxDevice::destroySurface()
    {
        if (this->_surface == VK_NULL_HANDLE)
            return;
        // 销毁
        LOGI("[BooGfx:GfxDevice]::destroy surface");
        this->waitDeviceIdle();
        this->cleanSwapChain();
        this->_vkDestroySurfaceKHR(this->_vkinstance, this->_surface, nullptr);
        this->_surface = VK_NULL_HANDLE;
    }

    void GfxDevice::_initPhysicalDevice()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Initializing physical device");
        this->_physicalDevice = VK_NULL_HANDLE;
        uint32_t deviceCount = 0;
        /* 第三个参数为空，则表示该函数为读取功能 */
        this->_vkEnumeratePhysicalDevices(this->_vkinstance, &deviceCount, nullptr);
        if (deviceCount == 0)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_PHYSICAL_DEVICE;
            LOGE("[BooGfx:GfxDevice]::No GPU with Vulkan support found");
            return;
        }
        std::vector<VkPhysicalDevice> devices(deviceCount);
        this->_vkEnumeratePhysicalDevices(this->_vkinstance, &deviceCount,
                                          devices.data());
        for (const auto &device : devices)
        {
            if (this->_isDeviceSuitable(device))
            {
                this->_physicalDevice = device;
                break;
            }
        }

        if (this->_physicalDevice == VK_NULL_HANDLE)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_PHYSICAL_DEVICE;
            LOGE("[BooGfx:GfxDevice]::Failed to find a suitable GPU");
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Physical device initialized successfully");
    }

    bool GfxDevice::_isDeviceSuitable(VkPhysicalDevice device)
    {
        //    VkPhysicalDeviceProperties deviceProperties;
        //    PFN_vkGetPhysicalDeviceProperties vkGetPhysicalDeviceProperties =
        //    (PFN_vkGetPhysicalDeviceProperties)this->_vkGetInstanceProcAddr(nullptr,
        //    "vkGetPhysicalDeviceProperties"); vkGetPhysicalDeviceProperties(device,
        //    &deviceProperties);
        //    /*     纹理压缩、64为浮点、多窗口渲染是否支持，通过下面函数查询 */
        //    VkPhysicalDeviceFeatures deviceFeatures;
        //    PFN_vkGetPhysicalDeviceFeatures vkGetPhysicalDeviceFeatures =
        //    (PFN_vkGetPhysicalDeviceFeatures)this->_vkGetInstanceProcAddr(nullptr,
        //    "vkGetPhysicalDeviceFeatures"); vkGetPhysicalDeviceFeatures(device,
        //    &deviceFeatures);
        // 1. 查找队列族（现在支持无 surface）
        QueueFamilyIndices indices = this->_findQueueFamilies(device);
        if (!indices.isComplete())
        {
            return false;
        }
        // 2. 检查设备扩展
        bool extensionsSupported = this->_checkDeviceExtensionSupport(device);
        if (!extensionsSupported)
        {
            return false;
        }
        if (this->_surface != VK_NULL_HANDLE)
        {
            bool swapChainAdequate = false;
            SwapChainSupportDetails swapChainSupport =
                this->_querySwapChainSupport(device);
            swapChainAdequate = !swapChainSupport.formats.empty() &&
                                !swapChainSupport.presentModes.empty();
            if (!swapChainAdequate)
            {
                return false;
            }
        }
        else
        {
            // 无 surface 模式：不需要交换链，直接通过
            LOGI("[BooGfx:GfxDevice]::No surface present, skipping swapchain check");
        }
        return true;
    }

    bool GfxDevice::_checkDeviceExtensionSupport(VkPhysicalDevice device)
    {
        // 检查物理 GPU 设备是否支持当前程序所需的所有 Vulkan 设备扩展（Extensions）
        // 如果支持，返回 true；否则返回 false）
        uint32_t extensionCount;
        this->_vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                                    nullptr);

        // 得到该 GPU 所有支持的扩展名称和版本信息
        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        this->_vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                                    availableExtensions.data());

        std::set<std::string> requiredExtensions(DeviceExtensions.begin(),
                                                 DeviceExtensions.end());
        for (const auto &extension : availableExtensions)
        {
            requiredExtensions.erase(extension.extensionName);
        }
        // 删除支持的扩展名称,如果 requiredExtensions 为空,则表示所有扩展都支持
        return requiredExtensions.empty();
    }

    void GfxDevice::_createLogicalDevice()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        QueueFamilyIndices indices = this->_findQueueFamilies(this->_physicalDevice);
        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
        std::set<uint32_t> uniqueQueueFamilies = {(uint32_t)indices.graphicsFamily,
                                                  (uint32_t)indices.presentFamily};
        float queuePriority = 1.0f;
        for (uint32_t queueFamily : uniqueQueueFamilies)
        {
            VkDeviceQueueCreateInfo queueCreateInfo{};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            queueCreateInfos.push_back(queueCreateInfo);
        }
        /* 指定应用程序使用的设备特性 */
        VkPhysicalDeviceFeatures deviceFeatures = {};
        deviceFeatures.geometryShader = VK_FALSE;
        deviceFeatures.tessellationShader = VK_FALSE; // 例如禁用曲面细分
        /*创建逻辑设备*/
        VkDeviceCreateInfo createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.queueCreateInfoCount =
            static_cast<uint32_t>(queueCreateInfos.size());
        createInfo.pQueueCreateInfos = queueCreateInfos.data();
        createInfo.pEnabledFeatures = &deviceFeatures;
        /* // For macos */
        std::vector<const char *> localDeviceExtensions = DeviceExtensions;
        uint32_t extensionCount;
        this->_vkEnumerateDeviceExtensionProperties(this->_physicalDevice, nullptr,
                                                    &extensionCount, nullptr);
        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        this->_vkEnumerateDeviceExtensionProperties(this->_physicalDevice, nullptr,
                                                    &extensionCount,
                                                    availableExtensions.data());
        for (const auto &extension : availableExtensions)
        {
            if (strcmp(extension.extensionName, "VK_KHR_portability_subset") == 0)
            {
                localDeviceExtensions.push_back("VK_KHR_portability_subset");
                break;
            }
        }
        createInfo.enabledExtensionCount =
            static_cast<uint32_t>(localDeviceExtensions.size());
        createInfo.ppEnabledExtensionNames = localDeviceExtensions.data();
#if VK_VALIDATION_LAYER_ENABLE
        createInfo.enabledLayerCount = static_cast<uint32_t>(ValidationLayers.size());
        createInfo.ppEnabledLayerNames = ValidationLayers.data();
#else
        createInfo.enabledLayerCount = 0;
#endif
        //        if (this->_physicalDevice == VK_NULL_HANDLE) {
        //            LOGE("[BooGfx] Physical device is NULL!");
        //            return;
        //        }
        //        if (this->_vkCreateDevice == VK_NULL_HANDLE) {
        //            LOGE("[BooGfx] Physical device is NULL!");
        //            return;
        //        }
        //        LOGI("[BooGfx:GfxDevice]::Creating logical device5");
        //        LOGI("[BooGfx] createInfo.queueCreateInfoCount: %u",
        //        createInfo.queueCreateInfoCount); LOGI("[BooGfx]
        //        createInfo.enabledExtensionCount: %u",
        //        createInfo.enabledExtensionCount); LOGI("[BooGfx]
        //        createInfo.enabledLayerCount: %u", createInfo.enabledLayerCount);
        //        // 检查 queueCreateInfos 是否有效
        //        for (uint32_t i = 0; i < createInfo.queueCreateInfoCount; i++) {
        //            LOGI("[BooGfx] queueCreateInfo[%u].queueFamilyIndex: %u",
        //                 i, createInfo.pQueueCreateInfos[i].queueFamilyIndex);
        //        }
        //
        //        // 检查扩展
        //        for (uint32_t i = 0; i < createInfo.enabledExtensionCount; i++) {
        //            LOGI("[BooGfx] Extension[%u]: %s", i,
        //            createInfo.ppEnabledExtensionNames[i]);
        //        }

        if (this->_vkCreateDevice(this->_physicalDevice, &createInfo, nullptr,
                                  &this->_vkdevice) != VK_SUCCESS)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_LOGICAL_DEVICE;
            LOGE("[BooGfx:GfxDevice]::Failed to create logical device");
            return;
        }

        this->_vulkanInitDevice();
        this->vkGetDeviceQueue(indices.graphicsFamily, 0, &this->_graphicsQueue);
        LOGI("[BooGfx:GfxDevice]::Logical device created successfully");
    }

    void GfxDevice::_vulkanInitDevice()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        this->_vkGetDeviceQueue = (PFN_vkGetDeviceQueue)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkGetDeviceQueue");
        this->_vkCreateCommandPool =
            (PFN_vkCreateCommandPool)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateCommandPool");
        this->_vkCreateSwapchainKHR =
            (PFN_vkCreateSwapchainKHR)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateSwapchainKHR");
        this->_vkDestroySwapchainKHR =
            (PFN_vkDestroySwapchainKHR)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroySwapchainKHR");
        this->_vkGetSwapchainImagesKHR =
            (PFN_vkGetSwapchainImagesKHR)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkGetSwapchainImagesKHR");
        this->_vkCreateImageView = (PFN_vkCreateImageView)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateImageView");
        this->_vkDestroyImageView =
            (PFN_vkDestroyImageView)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkDestroyImageView");
        this->_vkCreateSemaphore = (PFN_vkCreateSemaphore)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateSemaphore");
        this->_vkCreateFence = (PFN_vkCreateFence)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateFence");
        this->_vkDestroySemaphore =
            (PFN_vkDestroySemaphore)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkDestroySemaphore");
        this->_vkDestroyFence = (PFN_vkDestroyFence)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDestroyFence");
        this->_vkWaitForFences = (PFN_vkWaitForFences)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkWaitForFences");
        this->_vkResetFences = (PFN_vkResetFences)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkResetFences");
        this->_vkAcquireNextImageKHR =
            (PFN_vkAcquireNextImageKHR)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkAcquireNextImageKHR");
        this->_vkGetFenceStatus = (PFN_vkGetFenceStatus)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkGetFenceStatus");
        this->_vkWaitForFences = (PFN_vkWaitForFences)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkWaitForFences");
        this->_vkResetFences = (PFN_vkResetFences)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkResetFences");
        this->_vkQueuePresentKHR = (PFN_vkQueuePresentKHR)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkQueuePresentKHR");
        this->_vkCreateRenderPass =
            (PFN_vkCreateRenderPass)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkCreateRenderPass");
        this->_vkDestroyRenderPass =
            (PFN_vkDestroyRenderPass)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyRenderPass");
        this->_vkQueueSubmit = (PFN_vkQueueSubmit)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkQueueSubmit");
        this->_vkDeviceWaitIdle = (PFN_vkDeviceWaitIdle)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDeviceWaitIdle");
        this->_vkQueueWaitIdle = (PFN_vkQueueWaitIdle)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkQueueWaitIdle");
        this->_vkFreeCommandBuffers =
            (PFN_vkFreeCommandBuffers)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkFreeCommandBuffers");
        this->_vkCreateFramebuffer =
            (PFN_vkCreateFramebuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateFramebuffer");
        this->_vkDestroyFramebuffer =
            (PFN_vkDestroyFramebuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyFramebuffer");
        this->_vkAllocateCommandBuffers =
            (PFN_vkAllocateCommandBuffers)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkAllocateCommandBuffers");

        this->_vkCreateBuffer = (PFN_vkCreateBuffer)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateBuffer");
        this->_vkGetBufferMemoryRequirements =
            (PFN_vkGetBufferMemoryRequirements)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkGetBufferMemoryRequirements");
        this->_vkDestroyBuffer = (PFN_vkDestroyBuffer)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDestroyBuffer");
        this->_vkAllocateMemory = (PFN_vkAllocateMemory)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkAllocateMemory");
        this->_vkBindBufferMemory =
            (PFN_vkBindBufferMemory)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkBindBufferMemory");
        this->_vkFreeMemory = (PFN_vkFreeMemory)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkFreeMemory");
        this->_vkFlushMappedMemoryRanges =
            (PFN_vkFlushMappedMemoryRanges)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkFlushMappedMemoryRanges");
        this->_vkUnmapMemory = (PFN_vkUnmapMemory)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkUnmapMemory");
        this->_vkMapMemory = (PFN_vkMapMemory)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkMapMemory");
        this->_vkCmdCopyBuffer = (PFN_vkCmdCopyBuffer)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCmdCopyBuffer");

        this->_vkCreateShaderModule =
            (PFN_vkCreateShaderModule)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateShaderModule");
        this->_vkDestroyShaderModule =
            (PFN_vkDestroyShaderModule)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyShaderModule");
        this->_vkCreatePipelineLayout =
            (PFN_vkCreatePipelineLayout)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreatePipelineLayout");
        this->_vkDestroyPipeline = (PFN_vkDestroyPipeline)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDestroyPipeline");
        this->_vkCreateGraphicsPipelines =
            (PFN_vkCreateGraphicsPipelines)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateGraphicsPipelines");
        this->_vkDestroyPipelineLayout =
            (PFN_vkDestroyPipelineLayout)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyPipelineLayout");

        this->_vkResetCommandBuffer =
            (PFN_vkResetCommandBuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkResetCommandBuffer");
        this->_vkBeginCommandBuffer =
            (PFN_vkBeginCommandBuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkBeginCommandBuffer");
        this->_vkEndCommandBuffer =
            (PFN_vkEndCommandBuffer)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkEndCommandBuffer");

        this->_vkCmdBeginRenderPass =
            (PFN_vkCmdBeginRenderPass)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdBeginRenderPass");
        this->_vkCmdEndRenderPass =
            (PFN_vkCmdEndRenderPass)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkCmdEndRenderPass");

        this->_vkCmdBindPipeline = (PFN_vkCmdBindPipeline)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCmdBindPipeline");

        this->_vkCmdSetStencilReference =
            (PFN_vkCmdSetStencilReference)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdSetStencilReference");
        this->_vkCmdSetStencilCompareMask =
            (PFN_vkCmdSetStencilCompareMask)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdSetStencilCompareMask");
        this->_vkCmdSetStencilWriteMask =
            (PFN_vkCmdSetStencilWriteMask)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdSetStencilWriteMask");

        this->_vkCmdSetViewport = (PFN_vkCmdSetViewport)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCmdSetViewport");
        this->_vkCmdSetScissor = (PFN_vkCmdSetScissor)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCmdSetScissor");
        this->_vkCmdBindVertexBuffers =
            (PFN_vkCmdBindVertexBuffers)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdBindVertexBuffers");
        this->_vkCmdBindIndexBuffer =
            (PFN_vkCmdBindIndexBuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdBindIndexBuffer");
        this->_vkCmdDrawIndexed = (PFN_vkCmdDrawIndexed)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCmdDrawIndexed");
        this->_vkCmdPushConstants =
            (PFN_vkCmdPushConstants)this->_vkGetDeviceProcAddr(this->_vkdevice,
                                                               "vkCmdPushConstants");

        this->_vkCreateImage = (PFN_vkCreateImage)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateImage");
        this->_vkDestroyImage = (PFN_vkDestroyImage)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDestroyImage");
        this->_vkBindImageMemory = (PFN_vkBindImageMemory)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkBindImageMemory");
        this->_vkGetImageMemoryRequirements =
            (PFN_vkGetImageMemoryRequirements)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkGetImageMemoryRequirements");
        this->_vkCreateSampler = (PFN_vkCreateSampler)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkCreateSampler");
        this->_vkDestroySampler = (PFN_vkDestroySampler)this->_vkGetDeviceProcAddr(
            this->_vkdevice, "vkDestroySampler");
        this->_vkCmdPipelineBarrier =
            (PFN_vkCmdPipelineBarrier)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdPipelineBarrier");
        this->_vkCmdCopyBufferToImage =
            (PFN_vkCmdCopyBufferToImage)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdCopyBufferToImage");
        this->_vkCmdClearColorImage =
            (PFN_vkCmdClearColorImage)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdClearColorImage");
        this->_vkCmdCopyImageToBuffer =
            (PFN_vkCmdCopyImageToBuffer)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdCopyImageToBuffer");

        // Descriptor Set Layout
        this->_vkCreateDescriptorSetLayout =
            (PFN_vkCreateDescriptorSetLayout)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateDescriptorSetLayout");
        this->_vkDestroyDescriptorSetLayout =
            (PFN_vkDestroyDescriptorSetLayout)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyDescriptorSetLayout");
        // Descriptor Pool
        this->_vkCreateDescriptorPool =
            (PFN_vkCreateDescriptorPool)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCreateDescriptorPool");
        this->_vkDestroyDescriptorPool =
            (PFN_vkDestroyDescriptorPool)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkDestroyDescriptorPool");
        // Descriptor Set
        this->_vkAllocateDescriptorSets =
            (PFN_vkAllocateDescriptorSets)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkAllocateDescriptorSets");
        this->_vkFreeDescriptorSets =
            (PFN_vkFreeDescriptorSets)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkFreeDescriptorSets");
        // Bindless Texture
        this->_vkUpdateDescriptorSets =
            (PFN_vkUpdateDescriptorSets)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkUpdateDescriptorSets");
        this->_vkCmdBindDescriptorSets =
            (PFN_vkCmdBindDescriptorSets)this->_vkGetDeviceProcAddr(
                this->_vkdevice, "vkCmdBindDescriptorSets");
    }

    /**
     * @brief 创建命令池
     */
    void GfxDevice::_createCommandPool()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Creating command pool");

        QueueFamilyIndices queueFamilyIndices =
            this->_findQueueFamilies(this->_physicalDevice);
        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        /*  // 每个命令池只能分配在单一类型队列上提交的Command
         * Buffer。我们将记录绘图命令，这就是我们选择图形队列系列的原因。 */
        poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily;
        /*  // 创建Command Pool */
        if (this->vkCreateCommandPool(&poolInfo, nullptr, &this->_commandPool) !=
            VK_SUCCESS)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_COMMAND_POOL;
            LOGE("[BooGfx:GfxDevice]::Failed to create command pool");
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Command pool created successfully");
    }

    void GfxDevice::_createSwapChainKHR()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Creating swap chain");
        SwapChainSupportDetails swapChainSupport =
            this->_querySwapChainSupport(this->_physicalDevice);
        if (swapChainSupport.formats.empty() ||
            swapChainSupport.presentModes.empty())
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_SWAP_CHAIN;
            LOGE("[BooGfx:GfxDevice]::No compatible surface formats or presentation "
                 "modes found");
            return;
        }

        VkSurfaceFormatKHR surfaceFormat =
            this->_chooseSwapSurfaceFormat(swapChainSupport.formats);
        VkPresentModeKHR presentMode =
            this->_chooseSwapPresentMode(swapChainSupport.presentModes);
        VkExtent2D extent = this->_chooseSwapExtent(swapChainSupport.capabilities);
        this->_swapChainImageFormat = surfaceFormat.format;
        this->_swapChainExtent = extent;

        uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
        if (swapChainSupport.capabilities.maxImageCount > 0 &&
            imageCount > swapChainSupport.capabilities.maxImageCount)
        {
            imageCount = swapChainSupport.capabilities.maxImageCount;
        }
        VkSwapchainCreateInfoKHR createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = this->_surface;
        createInfo.minImageCount = imageCount;
        createInfo.imageFormat = surfaceFormat.format;
        createInfo.imageColorSpace = surfaceFormat.colorSpace;
        createInfo.imageExtent = extent;
        createInfo.imageArrayLayers =
            1; /* // 用于指定每个图像所包含的层次。除了VR场景外，一般都是1. */
        createInfo.imageUsage =
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT; /*  //
                                                    指定我们在图像上的操作，此处我们将图像作为颜色来使用
                                                  */
        // 使用 pre-multiplied alpha 来支持窗口透明
        createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        /**
         * VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR - 不透明（之前的设置）
         * VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR - 预乘 Alpha（用于透明窗口）
         * VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR - 后乘 Alpha
         * VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR - 继承
         */
        QueueFamilyIndices indices = this->_findQueueFamilies(this->_physicalDevice);
        uint32_t queueFamilyIndices[] = {(uint32_t)indices.graphicsFamily,
                                         (uint32_t)indices.presentFamily};

        if (indices.graphicsFamily != indices.presentFamily)
        {
            createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            createInfo.queueFamilyIndexCount = 2;
            createInfo.pQueueFamilyIndices = queueFamilyIndices;
        }
        else
        {
            createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            createInfo.queueFamilyIndexCount = 0;     /* // Optional */
            createInfo.pQueueFamilyIndices = nullptr; /* // Optional */
        }

        // createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
        createInfo.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
        LOGI("[BooGfx:GfxDevice]::Selected transform transform: %d",createInfo.preTransform);
        createInfo.presentMode = presentMode;
        createInfo.clipped = VK_TRUE;

        createInfo.oldSwapchain = VK_NULL_HANDLE;
        if (this->vkCreateSwapchainKHR(&createInfo, nullptr, &this->_swapChain) != VK_SUCCESS)
        {
            this->_errorCode = GFX_DEVICE_ERROR_INVALID_SWAP_CHAIN;
            this->_swapChain = VK_NULL_HANDLE;
            LOGE("[BooGfx:GfxDevice]::Failed to create swap chain");
            return;
        }
        /* // 创建交换链图像数组 */
        this->_swapChainImages.resize(imageCount);
        /* // 用vkGetSwapchainImagesKHR查询最终的图像数量 */
        this->vkGetSwapchainImagesKHR(this->_swapChain, &imageCount, nullptr);
        this->vkGetSwapchainImagesKHR(this->_swapChain, &imageCount, this->_swapChainImages.data());
        LOGI("[BooGfx:GfxDevice]::Swap chain created successfully");
    }

    void GfxDevice::_cleanSwapChainKHR()
    {
        if (this->_swapChain != VK_NULL_HANDLE)
        {
            this->vkDestroySwapchainKHR(this->_swapChain, nullptr);
            this->_swapChain = VK_NULL_HANDLE;
        }
    }

    /* // https://www.iogl.cn/tutorial/swapchain */
    VkSurfaceFormatKHR GfxDevice::_chooseSwapSurfaceFormat(
        const std::vector<VkSurfaceFormatKHR> &availableFormats)
    {
        // for (const auto &availableFormat : availableFormats)
        // {
        //     LOGI("[BooGfx:GfxDevice]::Selected format: %d %d",
        //     availableFormat.format, availableFormat.colorSpace);
        // }
        // 优先选择 B8G8R8A8_sRGB + SRGB
        for (const auto &availableFormat : availableFormats)
        {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                LOGI("[BooGfx:GfxDevice]::Selected format: VK_FORMAT_B8G8R8A8_SRGB");
                return availableFormat;
            }
        }
        // 优先选择 R8G8R8A8_sRGB + SRGB
        for (const auto &availableFormat : availableFormats)
        {
            if (availableFormat.format == VK_FORMAT_R8G8B8A8_SRGB &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                LOGI("[BooGfx:GfxDevice]::Selected format: VK_FORMAT_R8G8B8A8_SRGB");
                return availableFormat;
            }
        }

        // /*    // 优先选择 B8G8R8A8_UNORM + SRGB(HarmonyOS 友好）) */
        // for (const auto &availableFormat : availableFormats)
        // {
        //     if (availableFormat.format == VK_FORMAT_R8G8B8A8_SRGB &&
        //         availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        //     {
        //         LOGI("[BooGfx:GfxDevice]::Selected format: %d",
        //         availableFormat.format); return availableFormat;
        //     }
        // }
        // /*    // 次优选择：任何带 Alpha 的格式 */
        // for (const auto &format : availableFormats)
        // {
        //     if (format.format == VK_FORMAT_R8G8B8A8_UNORM)
        //     {
        //         LOGI("[BooGfx:GfxDevice]::Selected format: %d", format.format);
        //         return format;
        //     }
        // }
        // // 备选：BGRA（某些设备支持）
        // for (const auto &format : availableFormats)
        // {
        //     if (format.format == VK_FORMAT_B8G8R8A8_UNORM)
        //     {
        //         LOGI("[BooGfx:GfxDevice]::Selected format: %d", format.format);
        //         return format;
        //     }
        // }
        // LOGI("[BooGfx:GfxDevice]::Selected format: %d",
        // availableFormats[0].format);
        return availableFormats[0];
    }

    // /* // https://www.iogl.cn/tutorial/swapchain */
    VkPresentModeKHR GfxDevice::_chooseSwapPresentMode(
        const std::vector<VkPresentModeKHR> &availablePresentModes)
    {
        for (const auto &availablePresentMode : availablePresentModes)
        {
            if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
            {
                return availablePresentMode;
            }
        }

        return VK_PRESENT_MODE_FIFO_KHR;
    }

    VkExtent2D
    GfxDevice::_chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities)
    {
        if (capabilities.currentExtent.width !=
            std::numeric_limits<uint32_t>::max())
        {
            return capabilities.currentExtent;
        }
        else
        {
            VkExtent2D actualExtent = {static_cast<uint32_t>(this->_viewWidth),
                                       static_cast<uint32_t>(this->_viewHeight)};
            actualExtent.width =
                std::clamp(actualExtent.width, capabilities.minImageExtent.width,
                           capabilities.maxImageExtent.width);
            actualExtent.height =
                std::clamp(actualExtent.height, capabilities.minImageExtent.height,
                           capabilities.maxImageExtent.height);
            return actualExtent;
        }
    }

    /**
     * @brief 创建交换链图像视图
     *
     */
    void GfxDevice::_createImageViews()
    {
        /*  // GfxMgr::Log("create ImageViews start..."); */
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Creating swap chain image views");

        this->_swapChainImageViews.resize(this->_swapChainImages.size());
        for (size_t i = 0; i < this->_swapChainImages.size(); i++)
        {
            VkImageViewCreateInfo createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = this->_swapChainImages[i];
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = this->_swapChainImageFormat;
            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.levelCount = 1;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.layerCount = 1;

            if (this->vkCreateImageView(&createInfo, nullptr,
                                        &this->_swapChainImageViews[i]) != VK_SUCCESS)
            {
                this->_errorCode = GFX_DEVICE_ERROR_CREATE_IMAGE_VIEW_FAILED;
                LOGE("[BooGfx:GfxDevice]::Failed to create swap chain image view at "
                     "index %zu",
                     i);
                return;
            }
        }
        LOGI("[BooGfx:GfxDevice]::Swap chain image views created successfully");
    }

    void GfxDevice::_cleanImageViews()
    {
        for (auto imageView : this->_swapChainImageViews)
        {
            this->vkDestroyImageView(imageView, nullptr);
        }
        this->_swapChainImageViews.clear();
        LOGI("[BooGfx:GfxDevice]::Swap chain image views cleaned successfully");
    }

    void GfxDevice::_createSyncObjects()
    {
        if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
        {
            return;
        }
        LOGI("[BooGfx:GfxDevice]::Creating synchronization objects");
        // 使用交换链图像数量
        size_t imageCount = this->_swapChainImages.size();
        this->_imageAvailableSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
        this->_renderFinishedSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
        this->_inFlightFences.resize(MAX_FRAMES_IN_FLIGHT);
        this->_imagesInFlight.resize(imageCount, VK_NULL_HANDLE);

        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        {
            this->vkCreateSemaphore(&semaphoreInfo, nullptr,
                                    &this->_imageAvailableSemaphores[i]);
            this->vkCreateSemaphore(&semaphoreInfo, nullptr,
                                    &this->_renderFinishedSemaphores[i]);
            this->vkCreateFence(&fenceInfo, nullptr, &this->_inFlightFences[i]);
        }
        LOGI("[BooGfx:GfxDevice]::Synchronization objects created successfully");
    }

    void GfxDevice::_cleanSyncObjects()
    {
        for (auto &fence : this->_inFlightFences)
        {
            if (fence != VK_NULL_HANDLE)
            {
                this->vkDestroyFence(fence, nullptr);
            }
        }
        this->_inFlightFences.clear();
        this->_imagesInFlight.clear();
        for (auto &semaphore : this->_imageAvailableSemaphores)
        {
            if (semaphore != VK_NULL_HANDLE)
            {
                this->vkDestroySemaphore(semaphore, nullptr);
            }
        }
        this->_imageAvailableSemaphores.clear();
        for (auto &semaphore : this->_renderFinishedSemaphores)
        {
            if (semaphore != VK_NULL_HANDLE)
            {
                this->vkDestroySemaphore(semaphore, nullptr);
            }
        }
        this->_renderFinishedSemaphores.clear();
    }

    void GfxDevice::resize(int width, int height)
    {
        this->_viewWidth = width;
        this->_viewHeight = height;
    }
    void GfxDevice::cleanSwapChain()
    {
        // 销毁
        this->_cleanSyncObjects();
        this->_cleanImageViews();
        this->_cleanSwapChainKHR();
    }
    void GfxDevice::resetSwapChain()
    {
        // 重建
        this->_createSwapChainKHR();
        this->_createImageViews();
        this->_createSyncObjects();
    }
    bool GfxDevice::getSurfaceViewReady()
    {
        if (this->_viewWidth == 0 || this->_viewHeight == 0)
        {
            return false;
        }
        return true;
    }
    bool GfxDevice::getSwapchainKHRReady()
    {
        if (this->_swapChain == VK_NULL_HANDLE)
        {
            return false;
        }
        return true;
    }
    void GfxDevice::waitDeviceIdle()
    {
        this->vkDeviceWaitIdle();
    }

    /**
     * @brief 阻塞CPU，直到 GPU 完成 上一帧
     * 的所有渲染任务（即关联到这个栅栏的命令全部执行完毕）。
     */
    void GfxDevice::frameFencesPrepare()
    {
        /* // std::cout << "update1" << this->_inFlightFences[currentFrame] <<
        std::endl;
        // 阻塞CPU，直到 GPU 完成 上一帧
        的所有渲染任务（即关联到这个栅栏的命令全部执行完毕）。
        // 相当于对 GPU 说："你先把上一帧的活干完，我再给你新任务"。
        // 防止 CPU 过快提交新帧，导致 GPU
        还在处理旧帧时，资源被意外覆盖（比如命令缓冲区被重用）
        // 确保交换链图像、Uniform 缓冲区等不会被同时读写。 */
        this->vkWaitForFences(1, &this->_inFlightFences[this->_currentFrame], VK_TRUE,
                              UINT64_MAX);
        /* // 重置任务完成标志
        // 将栅栏的状态从 "已触发"（ signaled） 重置为 "未触发"（unsignaled）。
        // 相当于把 "任务完成" 的标志牌翻回 "未完成" 状态。 */
        this->vkResetFences(1, &this->_inFlightFences[this->_currentFrame]);
    }

    /**
     * @brief 获取交换链图像是否可用
     * @param imageIndex 交换链图像索引
     * @return VkResult
     */
    VkResult GfxDevice::frameAcquireNextImage(uint32_t *imageIndex)
    {
        return this->vkAcquireNextImageKHR(
            this->_swapChain, UINT64_MAX,
            this->_imageAvailableSemaphores[this->_currentFrame], VK_NULL_HANDLE,
            imageIndex);
    }

    void GfxDevice::frameWaitImageInUse(uint32_t imageIndex)
    {
        const uint64_t FENCE_TIMEOUT_NS = 16666666;

        if (this->_imagesInFlight[imageIndex] != VK_NULL_HANDLE)
        {
            VkResult status = this->vkGetFenceStatus(this->_imagesInFlight[imageIndex]);
            if (status == VK_NOT_READY)
            {
                /**
                 * VK_NOT_READY:栅栏未触发，GPU仍在处理关联的操作
                 * VK_SUCCESS:栅栏已触发，关联的GPU操作已完成，可以安全复用图像
                 */
                // vkWaitForFences(this->_vkdevice, 1, &this->_imagesInFlight[imageIndex],
                // VK_TRUE, UINT64_MAX);
                VkResult waitResult = this->vkWaitForFences(
                    1, &this->_imagesInFlight[imageIndex], VK_TRUE, FENCE_TIMEOUT_NS);
                if (waitResult == VK_TIMEOUT)
                {
                    // LOGW("Fence wait timeout for image %u, resetting...", imageIndex);
                    // 超时处理：强制重置 fence
                    this->vkResetFences(1, &this->_imagesInFlight[imageIndex]);
                }
                else if (waitResult != VK_SUCCESS)
                {
                    // LOGW("Fence wait failed with result %d for image %u", waitResult,
                    // imageIndex);
                }
            }
            else if (status != VK_SUCCESS)
            {
                // LOGW("Fence status check failed with result %d for image %u", status,
                // imageIndex);
            }
        }
        this->_imagesInFlight[imageIndex] =
            this->_inFlightFences[this->_currentFrame];
    }

    void GfxDevice::frameSubmitCommands(
        uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers)
    {
        // 等待信号量配置（图像可用时触发）
        VkSemaphore waitSemaphores[] = {
            this->_imageAvailableSemaphores[this->_currentFrame]};
        VkPipelineStageFlags waitStages[] = {
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        // 完成渲染后触发的信号量
        VkSemaphore signalSemaphores[] = {
            this->_renderFinishedSemaphores[this->_currentFrame]};
        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.pNext =
            nullptr; // 显式设置为 nullptr，避免默认值为 VK_NULL_HANDLE 导致的错误
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());
        submitInfo.pCommandBuffers = commandBuffers.data();
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;
        VkResult submitResult =
            this->vkQueueSubmit(this->_graphicsQueue, 1, &submitInfo,
                                this->_inFlightFences[this->_currentFrame]);
        if (submitResult != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxDevice]::Failed to submit draw command buffer");
        }
    }

    VkResult GfxDevice::framePresentFrame(uint32_t imageIndex)
    {
        VkSemaphore signalSemaphores[] = {
            this->_renderFinishedSemaphores[this->_currentFrame]};
        VkSwapchainKHR swapChains[] = {this->_swapChain};
        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;
        presentInfo.pImageIndices = &imageIndex;
        return this->vkQueuePresentKHR(this->_presentQueue, &presentInfo);
    }

    void GfxDevice::frameFencesComplete()
    {
        this->_currentFrame = (this->_currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
    }

    QueueFamilyIndices GfxDevice::_findQueueFamilies(VkPhysicalDevice device)
    {
        // 遍历物理显卡（GPU）上的所有队列族（Queue
        // Families），从中找出支持图形渲染的队列族和支持向屏幕呈现（显示）图像的队列族，并记录它们的索引编号。
        QueueFamilyIndices indices;
        // 用于查询 GPU 有哪些队列族。
        uint32_t queueFamilyCount = 0;
        this->_vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                                        nullptr);
        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        this->_vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                                        queueFamilies.data());

        int index = 0;
        for (const auto &queueFamily : queueFamilies)
        {
            // 1. 找图形队列
            if (queueFamily.queueFlags &
                VK_QUEUE_GRAPHICS_BIT)
            { /* // 目前，我们只要寻找图形队列即可 */
                //                LOGI("[BooGfx] Supports graphics: %d",index);
                indices.graphicsFamily = index;
                // 默认用图形队列作为显示队列（大多数情况适用）
                //                LOGI("[BooGfx] presentFamily: %d,
                //                %d",indices.presentFamily,indices.presentFamily < 0);
                if (indices.presentFamily < 0)
                {
                    indices.presentFamily = index;
                    //                    LOGI("[BooGfx] Setting presentFamily to graphics
                    //                    index %d (default)", index);
                }
            }
            // 2. 如果有 surface，精确检查显示支持情况
            if (this->_surface != VK_NULL_HANDLE)
            {
                VkBool32 presentSupport = false;
                // 检查队列是否支持向屏幕呈现（显示）图像
                this->_vkGetPhysicalDeviceSurfaceSupportKHR(device, index, this->_surface,
                                                            &presentSupport);
                if (presentSupport)
                {
                    //                    LOGI("[BooGfx] Found present queue at index %d",
                    //                    index);
                    indices.presentFamily = index;
                }
                else
                {
                    //                    LOGI("[BooGfx] Queue family %d does NOT support
                    //                    present", index);
                }
            }
            else
            {
                //                LOGI("[BooGfx] No surface, skipping present support
                //                check");
            }
            //            LOGI("[BooGfx] Current state - graphicsFamily: %d,
            //            presentFamily: %d",indices.graphicsFamily,
            //            indices.presentFamily);
            if (indices.isComplete())
            {
                break;
            }
            index++;
        }
        return indices;
    }

    SwapChainSupportDetails
    GfxDevice::_querySwapChainSupport(VkPhysicalDevice device)
    {
        SwapChainSupportDetails details;
        /* // 与交换链相关的函数都需要device和surface这两个参数
        // 查询基础表面特性 */
        this->_vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, this->_surface,
                                                         &details.capabilities);
        /*  // 查询表面支持格式 */
        uint32_t formatCount;
        this->_vkGetPhysicalDeviceSurfaceFormatsKHR(device, this->_surface,
                                                    &formatCount, nullptr);
        if (formatCount != 0)
        {
            details.formats.resize(formatCount);
            this->_vkGetPhysicalDeviceSurfaceFormatsKHR(
                device, this->_surface, &formatCount, details.formats.data());
        }
        /* // 查询表面支持呈现模式 */
        uint32_t presentModeCount;
        this->_vkGetPhysicalDeviceSurfacePresentModesKHR(device, this->_surface,
                                                         &presentModeCount, nullptr);
        if (presentModeCount != 0)
        {
            details.presentModes.resize(presentModeCount);
            this->_vkGetPhysicalDeviceSurfacePresentModesKHR(
                device, this->_surface, &presentModeCount, details.presentModes.data());
        }
        return details;
    }
    VkSwapchainKHR GfxDevice::getSwapchainKHR()
    {
        return this->_swapChain;
    }

    VkExtent2D GfxDevice::getSwapChainExtent()
    {
        return this->_swapChainExtent;
    }

    VkFormat GfxDevice::getSwapChainImageFormat()
    {
        return this->_swapChainImageFormat;
    }

    std::vector<VkImageView> &GfxDevice::getSwapChainImageViews()
    {
        return this->_swapChainImageViews;
    }

    VkCommandPool GfxDevice::getCommandPool()
    {
        return this->_commandPool;
    }

    VkQueue GfxDevice::getGraphicsQueue()
    {
        return this->_graphicsQueue;
    }

    VkQueue GfxDevice::getPresentQueue()
    {
        return this->_presentQueue;
    }

    VkResult GfxDevice::createBuffer0(VkBufferUsageFlags usageFlags,
                                      VkDeviceSize bufferSize, VkBuffer *buffer,
                                      VkDeviceMemory *memory, void **bufferMapped)
    {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = bufferSize;
        bufferInfo.usage = usageFlags; // VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
                                       // VK_BUFFER_USAGE_VERTEX_BUFFER_BIT
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        VkResult result = this->vkCreateBuffer(&bufferInfo, nullptr, buffer);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxDevice]::Failed to create buffer");
            return result;
        }
        // 获取内存需求
        VkMemoryRequirements memRequirements;
        this->vkGetBufferMemoryRequirements(*buffer, &memRequirements);
        // 分配内存
        VkMemoryAllocateInfo memAlloc{};
        memAlloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        memAlloc.allocationSize = memRequirements.size;
        memAlloc.memoryTypeIndex = this->getMemoryTypeIndex(
            memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        result = this->vkAllocateMemory(&memAlloc, nullptr, memory);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxDevice]::Failed to allocate buffer memory");
            return result;
        }
        result = this->vkBindBufferMemory(*buffer, *memory, 0);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxDevice]::Failed to bind buffer memory");
            return result;
        }
        result = this->vkMapMemory(*memory, 0, bufferSize, 0, bufferMapped);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxDevice]::Failed to map buffer memory");
            return result;
        }
        return result;
    }

    VkResult GfxDevice::createBuffer1(VkBufferUsageFlags usageFlags,
                                      VkMemoryPropertyFlags memoryPropertyFlags,
                                      VkBuffer *buffer, VkDeviceMemory *memory,
                                      VkDeviceSize size, const void *data)
    {
        VkBufferCreateInfo bufferInfo = {};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.usage = usageFlags;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        bufferInfo.size = size;
        VkResult result = this->vkCreateBuffer(&bufferInfo, nullptr, buffer);
        if (result != VK_SUCCESS)
        {
            return result;
        }
        VkMemoryRequirements memReqs;
        this->vkGetBufferMemoryRequirements(*buffer, &memReqs);
        VkMemoryAllocateInfo memAlloc{};
        memAlloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        memAlloc.allocationSize = memReqs.size;
        uint32_t memTypeIndex =
            this->getMemoryTypeIndex(memReqs.memoryTypeBits, memoryPropertyFlags);
        if (memTypeIndex == UINT32_MAX)
        {
            this->vkDestroyBuffer(*buffer, nullptr);
            *buffer = VK_NULL_HANDLE;
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }
        memAlloc.memoryTypeIndex = memTypeIndex;
        result = this->vkAllocateMemory(&memAlloc, nullptr, memory);
        if (result != VK_SUCCESS)
        {
            this->vkDestroyBuffer(*buffer, nullptr);
            *buffer = VK_NULL_HANDLE;
            return result;
        }
        result = this->vkBindBufferMemory(*buffer, *memory, 0);
        if (result != VK_SUCCESS)
        {
            this->vkFreeMemory(*memory, nullptr);
            this->vkDestroyBuffer(*buffer, nullptr);
            *memory = VK_NULL_HANDLE;
            *buffer = VK_NULL_HANDLE;
            return result;
        }
        if (data != nullptr)
        {
            if (!(memoryPropertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT))
            {
                this->vkFreeMemory(*memory, nullptr);
                this->vkDestroyBuffer(*buffer, nullptr);
                *memory = VK_NULL_HANDLE;
                *buffer = VK_NULL_HANDLE;
                return VK_ERROR_MEMORY_MAP_FAILED;
            }
            void *mapped;
            result = this->vkMapMemory(*memory, 0, size, 0, &mapped);
            if (result != VK_SUCCESS)
            {
                this->vkFreeMemory(*memory, nullptr);
                this->vkDestroyBuffer(*buffer, nullptr);
                *memory = VK_NULL_HANDLE;
                *buffer = VK_NULL_HANDLE;
                return result;
            }
            memcpy(mapped, data, size);
            if (!(memoryPropertyFlags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
            {
                VkMappedMemoryRange mappedRange{};
                mappedRange.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
                mappedRange.memory = *memory;
                mappedRange.offset = 0;
                mappedRange.size = VK_WHOLE_SIZE;
                this->vkFlushMappedMemoryRanges(1, &mappedRange);
            }
            this->vkUnmapMemory(*memory);
        }
        return result;
    }

    uint32_t GfxDevice::getMemoryTypeIndex(uint32_t typeBits,
                                           VkMemoryPropertyFlags properties)
    {
        VkPhysicalDeviceMemoryProperties deviceMemoryProperties;
        this->_vkGetPhysicalDeviceMemoryProperties(this->_physicalDevice,
                                                   &deviceMemoryProperties);
        for (uint32_t i = 0; i < deviceMemoryProperties.memoryTypeCount; i++)
        {
            bool type_supported = (typeBits & (1 << i)) != 0;
            bool properties_supported =
                ((deviceMemoryProperties.memoryTypes[i].propertyFlags & properties) ==
                 properties);
            if (type_supported && properties_supported)
            {
                return i;
            }
        }
        return UINT32_MAX;
    }

    void GfxDevice::copyBuffer(VkBuffer src, VkBuffer dst, VkDeviceSize size)
    {
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = this->_commandPool;
        allocInfo.commandBufferCount = 1;

        VkCommandBuffer cmd;
        this->vkAllocateCommandBuffers(&allocInfo, &cmd);

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        this->vkBeginCommandBuffer(cmd, &beginInfo);

        VkBufferCopy copyRegion{};
        copyRegion.size = size;
        this->vkCmdCopyBuffer(cmd, src, dst, 1, &copyRegion);

        this->vkEndCommandBuffer(cmd);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &cmd;

        VkQueue queue = this->_graphicsQueue;
        this->vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
        this->vkQueueWaitIdle(queue);

        this->vkFreeCommandBuffers(this->_commandPool, 1, &cmd);
    }

    // ========== Vulkan Device Commands Implementation ==========

    // Queue Operations
    void GfxDevice::vkGetDeviceQueue(uint32_t queueFamilyIndex, uint32_t queueIndex,
                                     VkQueue *pQueue)
    {
        this->_vkGetDeviceQueue(this->_vkdevice, queueFamilyIndex, queueIndex,
                                pQueue);
    }

    VkResult GfxDevice::vkQueueSubmit(VkQueue queue, uint32_t submitCount,
                                      const VkSubmitInfo *pSubmits, VkFence fence)
    {
        return this->_vkQueueSubmit(queue, submitCount, pSubmits, fence);
    }

    VkResult GfxDevice::vkQueueWaitIdle(VkQueue queue)
    {
        return this->_vkQueueWaitIdle(queue);
    }

    VkResult GfxDevice::vkQueuePresentKHR(VkQueue queue,
                                          const VkPresentInfoKHR *pPresentInfo)
    {
        return this->_vkQueuePresentKHR(queue, pPresentInfo);
    }

    // Command Pool Operations
    VkResult
    GfxDevice::vkCreateCommandPool(const VkCommandPoolCreateInfo *pCreateInfo,
                                   const VkAllocationCallbacks *pAllocator,
                                   VkCommandPool *pCommandPool)
    {
        return this->_vkCreateCommandPool(this->_vkdevice, pCreateInfo, pAllocator,
                                          pCommandPool);
    }

    // Swapchain Operations
    VkResult
    GfxDevice::vkCreateSwapchainKHR(const VkSwapchainCreateInfoKHR *pCreateInfo,
                                    const VkAllocationCallbacks *pAllocator,
                                    VkSwapchainKHR *pSwapchain)
    {
        return this->_vkCreateSwapchainKHR(this->_vkdevice, pCreateInfo, pAllocator,
                                           pSwapchain);
    }

    void GfxDevice::vkDestroySwapchainKHR(VkSwapchainKHR swapchain,
                                          const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroySwapchainKHR(this->_vkdevice, swapchain, pAllocator);
    }

    VkResult GfxDevice::vkGetSwapchainImagesKHR(VkSwapchainKHR swapchain,
                                                uint32_t *pSwapchainImageCount,
                                                VkImage *pSwapchainImages)
    {
        return this->_vkGetSwapchainImagesKHR(this->_vkdevice, swapchain,
                                              pSwapchainImageCount, pSwapchainImages);
    }

    VkResult GfxDevice::vkAcquireNextImageKHR(VkSwapchainKHR swapchain,
                                              uint64_t timeout,
                                              VkSemaphore semaphore, VkFence fence,
                                              uint32_t *pImageIndex)
    {
        return this->_vkAcquireNextImageKHR(this->_vkdevice, swapchain, timeout,
                                            semaphore, fence, pImageIndex);
    }

    // Image View Operations
    VkResult GfxDevice::vkCreateImageView(const VkImageViewCreateInfo *pCreateInfo,
                                          const VkAllocationCallbacks *pAllocator,
                                          VkImageView *pView)
    {
        return this->_vkCreateImageView(this->_vkdevice, pCreateInfo, pAllocator,
                                        pView);
    }

    void GfxDevice::vkDestroyImageView(VkImageView imageView,
                                       const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyImageView(this->_vkdevice, imageView, pAllocator);
    }

    // Synchronization Primitives
    VkResult GfxDevice::vkCreateSemaphore(const VkSemaphoreCreateInfo *pCreateInfo,
                                          const VkAllocationCallbacks *pAllocator,
                                          VkSemaphore *pSemaphore)
    {
        return this->_vkCreateSemaphore(this->_vkdevice, pCreateInfo, pAllocator,
                                        pSemaphore);
    }

    void GfxDevice::vkDestroySemaphore(VkSemaphore semaphore,
                                       const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroySemaphore(this->_vkdevice, semaphore, pAllocator);
    }

    void GfxDevice::vkCmdPipelineBarrier(
        VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask,
        VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags,
        uint32_t memoryBarrierCount, const VkMemoryBarrier *pMemoryBarriers,
        uint32_t bufferMemoryBarrierCount,
        const VkBufferMemoryBarrier *pBufferMemoryBarriers,
        uint32_t imageMemoryBarrierCount,
        const VkImageMemoryBarrier *pImageMemoryBarriers)
    {
        this->_vkCmdPipelineBarrier(
            commandBuffer, srcStageMask, dstStageMask, dependencyFlags,
            memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount,
            pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
    }

    void GfxDevice::vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer,
                                           VkBuffer srcBuffer, VkImage dstImage,
                                           VkImageLayout dstImageLayout,
                                           uint32_t regionCount,
                                           const VkBufferImageCopy *pRegions)
    {
        this->_vkCmdCopyBufferToImage(commandBuffer, srcBuffer, dstImage,
                                      dstImageLayout, regionCount, pRegions);
    }

    void GfxDevice::vkCmdClearColorImage(VkCommandBuffer commandBuffer,
                                         VkImage image, VkImageLayout imageLayout,
                                         const VkClearColorValue *pColor,
                                         uint32_t rangeCount,
                                         const VkImageSubresourceRange *pRanges)
    {
        this->_vkCmdClearColorImage(commandBuffer, image, imageLayout, pColor,
                                    rangeCount, pRanges);
    }

    void GfxDevice::vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer,
                                           VkImage srcImage,
                                           VkImageLayout srcImageLayout,
                                           VkBuffer dstBuffer, uint32_t regionCount,
                                           const VkBufferImageCopy *pRegions)
    {
        this->_vkCmdCopyImageToBuffer(commandBuffer, srcImage, srcImageLayout,
                                      dstBuffer, regionCount, pRegions);
    }

    VkResult GfxDevice::vkCreateFence(const VkFenceCreateInfo *pCreateInfo,
                                      const VkAllocationCallbacks *pAllocator,
                                      VkFence *pFence)
    {
        return this->_vkCreateFence(this->_vkdevice, pCreateInfo, pAllocator, pFence);
    }

    void GfxDevice::vkDestroyFence(VkFence fence,
                                   const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyFence(this->_vkdevice, fence, pAllocator);
    }

    VkResult GfxDevice::vkWaitForFences(uint32_t fenceCount, const VkFence *pFences,
                                        VkBool32 waitAll, uint64_t timeout)
    {
        return this->_vkWaitForFences(this->_vkdevice, fenceCount, pFences, waitAll,
                                      timeout);
    }

    VkResult GfxDevice::vkResetFences(uint32_t fenceCount, const VkFence *pFences)
    {
        return this->_vkResetFences(this->_vkdevice, fenceCount, pFences);
    }

    VkResult GfxDevice::vkGetFenceStatus(VkFence fence)
    {
        return this->_vkGetFenceStatus(this->_vkdevice, fence);
    }

    // Framebuffer Operations
    VkResult
    GfxDevice::vkCreateFramebuffer(const VkFramebufferCreateInfo *pCreateInfo,
                                   const VkAllocationCallbacks *pAllocator,
                                   VkFramebuffer *pFramebuffer)
    {
        return this->_vkCreateFramebuffer(this->_vkdevice, pCreateInfo, pAllocator,
                                          pFramebuffer);
    }

    void GfxDevice::vkDestroyFramebuffer(VkFramebuffer framebuffer,
                                         const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyFramebuffer(this->_vkdevice, framebuffer, pAllocator);
    }

    // Render Pass Operations
    VkResult
    GfxDevice::vkCreateRenderPass(const VkRenderPassCreateInfo *pCreateInfo,
                                  const VkAllocationCallbacks *pAllocator,
                                  VkRenderPass *pRenderPass)
    {
        return this->_vkCreateRenderPass(this->_vkdevice, pCreateInfo, pAllocator,
                                         pRenderPass);
    }

    void GfxDevice::vkDestroyRenderPass(VkRenderPass renderPass,
                                        const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyRenderPass(this->_vkdevice, renderPass, pAllocator);
    }

    // Command Buffer Operations
    VkResult GfxDevice::vkAllocateCommandBuffers(
        const VkCommandBufferAllocateInfo *pAllocateInfo,
        VkCommandBuffer *pCommandBuffers)
    {
        return this->_vkAllocateCommandBuffers(this->_vkdevice, pAllocateInfo,
                                               pCommandBuffers);
    }

    void GfxDevice::vkFreeCommandBuffers(VkCommandPool commandPool,
                                         uint32_t commandBufferCount,
                                         const VkCommandBuffer *pCommandBuffers)
    {
        this->_vkFreeCommandBuffers(this->_vkdevice, commandPool, commandBufferCount,
                                    pCommandBuffers);
    }

    VkResult
    GfxDevice::vkBeginCommandBuffer(VkCommandBuffer commandBuffer,
                                    const VkCommandBufferBeginInfo *pBeginInfo)
    {
        return this->_vkBeginCommandBuffer(commandBuffer, pBeginInfo);
    }

    VkResult GfxDevice::vkEndCommandBuffer(VkCommandBuffer commandBuffer)
    {
        return this->_vkEndCommandBuffer(commandBuffer);
    }

    VkResult GfxDevice::vkResetCommandBuffer(VkCommandBuffer commandBuffer,
                                             VkCommandBufferResetFlags flags)
    {
        return this->_vkResetCommandBuffer(commandBuffer, flags);
    }

    // Shader Module Operations
    VkResult
    GfxDevice::vkCreateShaderModule(const VkShaderModuleCreateInfo *pCreateInfo,
                                    const VkAllocationCallbacks *pAllocator,
                                    VkShaderModule *pShaderModule)
    {
        return this->_vkCreateShaderModule(this->_vkdevice, pCreateInfo, pAllocator,
                                           pShaderModule);
    }

    void GfxDevice::vkDestroyShaderModule(VkShaderModule shaderModule,
                                          const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyShaderModule(this->_vkdevice, shaderModule, pAllocator);
    }

    // Pipeline Layout Operations
    VkResult
    GfxDevice::vkCreatePipelineLayout(const VkPipelineLayoutCreateInfo *pCreateInfo,
                                      const VkAllocationCallbacks *pAllocator,
                                      VkPipelineLayout *pPipelineLayout)
    {
        return this->_vkCreatePipelineLayout(this->_vkdevice, pCreateInfo, pAllocator,
                                             pPipelineLayout);
    }

    void GfxDevice::vkDestroyPipelineLayout(
        VkPipelineLayout pipelineLayout, const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyPipelineLayout(this->_vkdevice, pipelineLayout, pAllocator);
    }

    // Graphics Pipeline Operations
    VkResult GfxDevice::vkCreateGraphicsPipelines(
        VkPipelineCache pipelineCache, uint32_t createInfoCount,
        const VkGraphicsPipelineCreateInfo *pCreateInfos,
        const VkAllocationCallbacks *pAllocator, VkPipeline *pPipelines)
    {
        return this->_vkCreateGraphicsPipelines(this->_vkdevice, pipelineCache,
                                                createInfoCount, pCreateInfos,
                                                pAllocator, pPipelines);
    }

    void GfxDevice::vkDestroyPipeline(VkPipeline pipeline,
                                      const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyPipeline(this->_vkdevice, pipeline, pAllocator);
    }

    // Buffer Operations
    VkResult GfxDevice::vkCreateBuffer(const VkBufferCreateInfo *pCreateInfo,
                                       const VkAllocationCallbacks *pAllocator,
                                       VkBuffer *pBuffer)
    {
        return this->_vkCreateBuffer(this->_vkdevice, pCreateInfo, pAllocator,
                                     pBuffer);
    }

    void GfxDevice::vkDestroyBuffer(VkBuffer buffer,
                                    const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyBuffer(this->_vkdevice, buffer, pAllocator);
    }

    VkResult GfxDevice::vkBindBufferMemory(VkBuffer buffer, VkDeviceMemory memory,
                                           VkDeviceSize memoryOffset)
    {
        return this->_vkBindBufferMemory(this->_vkdevice, buffer, memory,
                                         memoryOffset);
    }

    void GfxDevice::vkGetBufferMemoryRequirements(
        VkBuffer buffer, VkMemoryRequirements *pMemoryRequirements)
    {
        this->_vkGetBufferMemoryRequirements(this->_vkdevice, buffer,
                                             pMemoryRequirements);
    }

    // Memory Operations
    VkResult GfxDevice::vkAllocateMemory(const VkMemoryAllocateInfo *pAllocateInfo,
                                         const VkAllocationCallbacks *pAllocator,
                                         VkDeviceMemory *pMemory)
    {
        return this->_vkAllocateMemory(this->_vkdevice, pAllocateInfo, pAllocator,
                                       pMemory);
    }

    void GfxDevice::vkFreeMemory(VkDeviceMemory memory,
                                 const VkAllocationCallbacks *pAllocator)
    {
        this->_vkFreeMemory(this->_vkdevice, memory, pAllocator);
    }

    VkResult GfxDevice::vkMapMemory(VkDeviceMemory memory, VkDeviceSize offset,
                                    VkDeviceSize size, VkMemoryMapFlags flags,
                                    void **ppData)
    {
        return this->_vkMapMemory(this->_vkdevice, memory, offset, size, flags,
                                  ppData);
    }

    void GfxDevice::vkUnmapMemory(VkDeviceMemory memory)
    {
        this->_vkUnmapMemory(this->_vkdevice, memory);
    }

    VkResult
    GfxDevice::vkFlushMappedMemoryRanges(uint32_t memoryRangeCount,
                                         const VkMappedMemoryRange *pMemoryRanges)
    {
        return this->_vkFlushMappedMemoryRanges(this->_vkdevice, memoryRangeCount,
                                                pMemoryRanges);
    }

    // Image Operations
    VkResult GfxDevice::vkCreateImage(const VkImageCreateInfo *pCreateInfo,
                                      const VkAllocationCallbacks *pAllocator,
                                      VkImage *pImage)
    {
        return this->_vkCreateImage(this->_vkdevice, pCreateInfo, pAllocator, pImage);
    }

    void GfxDevice::vkDestroyImage(VkImage image,
                                   const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyImage(this->_vkdevice, image, pAllocator);
    }

    void GfxDevice::vkGetImageMemoryRequirements(
        VkImage image, VkMemoryRequirements *pMemoryRequirements)
    {
        this->_vkGetImageMemoryRequirements(this->_vkdevice, image,
                                            pMemoryRequirements);
    }

    VkResult GfxDevice::vkBindImageMemory(VkImage image, VkDeviceMemory memory,
                                          VkDeviceSize memoryOffset)
    {
        return this->_vkBindImageMemory(this->_vkdevice, image, memory, memoryOffset);
    }

    VkResult GfxDevice::vkCreateSampler(const VkSamplerCreateInfo *pCreateInfo,
                                        const VkAllocationCallbacks *pAllocator,
                                        VkSampler *pSampler)
    {
        return this->_vkCreateSampler(this->_vkdevice, pCreateInfo, pAllocator,
                                      pSampler);
    }

    void GfxDevice::vkDestroySampler(VkSampler sampler,
                                     const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroySampler(this->_vkdevice, sampler, pAllocator);
    }

    // Command Recording
    void GfxDevice::vkCmdCopyBuffer(VkCommandBuffer commandBuffer,
                                    VkBuffer srcBuffer, VkBuffer dstBuffer,
                                    uint32_t regionCount,
                                    const VkBufferCopy *pRegions)
    {
        this->_vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, regionCount,
                               pRegions);
    }

    void GfxDevice::vkCmdBeginRenderPass(
        VkCommandBuffer commandBuffer,
        const VkRenderPassBeginInfo *pRenderPassBegin, VkSubpassContents contents)
    {
        this->_vkCmdBeginRenderPass(commandBuffer, pRenderPassBegin, contents);
    }

    void GfxDevice::vkCmdEndRenderPass(VkCommandBuffer commandBuffer)
    {
        this->_vkCmdEndRenderPass(commandBuffer);
    }

    void GfxDevice::vkCmdBindPipeline(VkCommandBuffer commandBuffer,
                                      VkPipelineBindPoint pipelineBindPoint,
                                      VkPipeline pipeline)
    {
        this->_vkCmdBindPipeline(commandBuffer, pipelineBindPoint, pipeline);
    }

    void GfxDevice::vkCmdSetStencilReference(VkCommandBuffer commandBuffer,
                                             VkStencilFaceFlags faceMask,
                                             uint32_t reference)
    {
        this->_vkCmdSetStencilReference(commandBuffer, faceMask, reference);
    }

    void GfxDevice::vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer,
                                               VkStencilFaceFlags faceMask,
                                               uint32_t compareMask)
    {
        this->_vkCmdSetStencilCompareMask(commandBuffer, faceMask, compareMask);
    }

    void GfxDevice::vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer,
                                             VkStencilFaceFlags faceMask,
                                             uint32_t writeMask)
    {
        this->_vkCmdSetStencilWriteMask(commandBuffer, faceMask, writeMask);
    }

    void GfxDevice::vkCmdSetViewport(VkCommandBuffer commandBuffer,
                                     uint32_t firstViewport, uint32_t viewportCount,
                                     const VkViewport *pViewports)
    {
        this->_vkCmdSetViewport(commandBuffer, firstViewport, viewportCount,
                                pViewports);
    }

    void GfxDevice::vkCmdSetScissor(VkCommandBuffer commandBuffer,
                                    uint32_t firstScissor, uint32_t scissorCount,
                                    const VkRect2D *pScissors)
    {
        this->_vkCmdSetScissor(commandBuffer, firstScissor, scissorCount, pScissors);
    }

    void GfxDevice::vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer,
                                           uint32_t firstBinding,
                                           uint32_t bindingCount,
                                           const VkBuffer *pBuffers,
                                           const VkDeviceSize *pOffsets)
    {
        this->_vkCmdBindVertexBuffers(commandBuffer, firstBinding, bindingCount,
                                      pBuffers, pOffsets);
    }

    void GfxDevice::vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer,
                                         VkBuffer buffer, VkDeviceSize offset,
                                         VkIndexType indexType)
    {
        this->_vkCmdBindIndexBuffer(commandBuffer, buffer, offset, indexType);
    }

    void GfxDevice::vkCmdPushConstants(VkCommandBuffer commandBuffer,
                                       VkPipelineLayout layout,
                                       VkShaderStageFlags stageFlags,
                                       uint32_t offset, uint32_t size,
                                       const void *pValues)
    {
        this->_vkCmdPushConstants(commandBuffer, layout, stageFlags, offset, size,
                                  pValues);
    }

    void GfxDevice::vkCmdDrawIndexed(VkCommandBuffer commandBuffer,
                                     uint32_t indexCount, uint32_t instanceCount,
                                     uint32_t firstIndex, int32_t vertexOffset,
                                     uint32_t firstInstance)
    {
        this->_vkCmdDrawIndexed(commandBuffer, indexCount, instanceCount, firstIndex,
                                vertexOffset, firstInstance);
    }

    VkResult GfxDevice::vkCreateDescriptorSetLayout(
        const VkDescriptorSetLayoutCreateInfo *pCreateInfo,
        const VkAllocationCallbacks *pAllocator,
        VkDescriptorSetLayout *pSetLayout)
    {
        return this->_vkCreateDescriptorSetLayout(this->_vkdevice, pCreateInfo,
                                                  pAllocator, pSetLayout);
    }

    void GfxDevice::vkDestroyDescriptorSetLayout(
        VkDescriptorSetLayout descriptorSetLayout,
        const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyDescriptorSetLayout(this->_vkdevice, descriptorSetLayout,
                                            pAllocator);
    }

    VkResult
    GfxDevice::vkCreateDescriptorPool(const VkDescriptorPoolCreateInfo *pCreateInfo,
                                      const VkAllocationCallbacks *pAllocator,
                                      VkDescriptorPool *pPool)
    {
        return this->_vkCreateDescriptorPool(this->_vkdevice, pCreateInfo, pAllocator,
                                             pPool);
    }

    void GfxDevice::vkDestroyDescriptorPool(
        VkDescriptorPool descriptorPool, const VkAllocationCallbacks *pAllocator)
    {
        this->_vkDestroyDescriptorPool(this->_vkdevice, descriptorPool, pAllocator);
    }

    // Descriptor Set
    VkResult GfxDevice::vkAllocateDescriptorSets(
        const VkDescriptorSetAllocateInfo *pAllocateInfo,
        VkDescriptorSet *pDescriptorSets)
    {
        return this->_vkAllocateDescriptorSets(this->_vkdevice, pAllocateInfo,
                                               pDescriptorSets);
    }

    void GfxDevice::vkFreeDescriptorSets(VkDescriptorPool descriptorPool,
                                         uint32_t descriptorSetCount,
                                         const VkDescriptorSet *pDescriptorSets)
    {
        this->_vkFreeDescriptorSets(this->_vkdevice, descriptorPool,
                                    descriptorSetCount, pDescriptorSets);
    }

    // Bindless Texture
    void GfxDevice::vkUpdateDescriptorSets(
        uint32_t descriptorWriteCount,
        const VkWriteDescriptorSet *pDescriptorWrites, uint32_t descriptorCopyCount,
        const VkCopyDescriptorSet *pDescriptorCopies)
    {
        this->_vkUpdateDescriptorSets(this->_vkdevice, descriptorWriteCount,
                                      pDescriptorWrites, descriptorCopyCount,
                                      pDescriptorCopies);
    }

    void GfxDevice::vkCmdBindDescriptorSets(
        VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint,
        VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount,
        const VkDescriptorSet *pDescriptorSets, uint32_t dynamicOffsetCount,
        const uint32_t *pDynamicOffsets)
    {
        this->_vkCmdBindDescriptorSets(commandBuffer, pipelineBindPoint, layout,
                                       firstSet, descriptorSetCount, pDescriptorSets,
                                       dynamicOffsetCount, pDynamicOffsets);
    }

    // Device Operations
    VkResult GfxDevice::vkDeviceWaitIdle()
    {
        return this->_vkDeviceWaitIdle(this->_vkdevice);
    }

    GfxDevice::~GfxDevice()
    {
    }
} // namespace BooGfx

//     void GfxDevice::_createInstance()
//     {
//         if (this->_errorCode != GFX_DEVICE_ERROR_NONE)
//         {
//             return;
//         }
//         LOGI("[BooGfx:GfxDevice]::Creating Vulkan instance");
//         this->_vkCreateInstance =
//         (PFN_vkCreateInstance)this->_vkGetInstanceProcAddr(
//             VK_NULL_HANDLE, "vkCreateInstance");
//         /**
//          * 程序信息
//          */
//         VkApplicationInfo appInfo = {};
//         appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
//         appInfo.pApplicationName = "Boo Engine";
//         appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
//         appInfo.pEngineName = "Boo Engine";
//         appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
//         appInfo.apiVersion = VK_API_VERSION_1_2;
//         /**
//          * 实例信息
//          */
//         VkInstanceCreateInfo createInfo = {};
//         createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
// #if defined(BOO_PLATFORM_APPLE)
//         // macOS/iOS 需要 Portability Enumeration (MoltenVK)
//         // VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR 是一个 Vulkan
//         扩展标识
//         // 这个标识在 macOS/iOS 的 MoltenVK 中需要，但在 Android 上不需要
//         createInfo.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
// #elif defined(BOO_PLATFORM_ANDROID)
//         // Android 和其他平台不需要此标识
//         createInfo.flags = 0;
// #elif defined(BOO_PLATFORM_HARMONYOS)
//         // HarmonyOS 和其他平台不需要此标识
//         createInfo.flags = 0;
// #endif
//         createInfo.pApplicationInfo = &appInfo;
//         auto extensions = this->_getRequiredExtensions();
//         createInfo.enabledExtensionCount =
//         static_cast<uint32_t>(extensions.size());
//         createInfo.ppEnabledExtensionNames = extensions.data();
//         createInfo.enabledLayerCount = 0;
//         createInfo.pNext = nullptr;
// #if VK_VALIDATION_LAYER_ENABLE
//         VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
//         debugCreateInfo.sType =
//         VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
//         debugCreateInfo.messageSeverity =
//         VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
//         VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
//         VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
//         debugCreateInfo.messageType =
//         VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
//         VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
//         VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
//         debugCreateInfo.pfnUserCallback = this->debugCallback;

//         createInfo.enabledLayerCount =
//         static_cast<uint32_t>(ValidationLayers.size());
//         createInfo.ppEnabledLayerNames = ValidationLayers.data();
//         createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT
//         *)&debugCreateInfo;
// #endif
//         VkResult result = this->_vkCreateInstance(&createInfo, nullptr,
//         &this->_vkinstance); if (result != VK_SUCCESS)
//         {
//             this->_errorCode = GFX_DEVICE_ERROR_INVALID_VULKAN_INSTANCE;
//             LOGE("[BooGfx:GfxDevice]::Failed to create Vulkan instance");
//             return;
//         }
//
//         LOGI("[BooGfx:GfxDevice]::Vulkan instance created successfully");
//     }
//     std::vector<const char *> GfxDevice::_getRequiredExtensions()
//     {
//         uint32_t glfwExtensionCount = 0;
//         const char **glfwExtensions;
// #if defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_MACOS)
//         // 在 Windows 或 macOS 上，GLFW 会自动添加必要的扩展，包括
//         VK_KHR_SURFACE_EXTENSION_NAME glfwExtensions =
//         glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
// #endif
//         std::vector<const char *> extensions(glfwExtensions,
//                                              glfwExtensions +
//                                              glfwExtensionCount);
// #if VK_VALIDATION_LAYER_ENABLE
//         extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME); //
//         添加调试扩展
// #endif
//         extensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
// #if defined(BOO_PLATFORM_MACOS)
//         // 在 macOS 或 iOS 这类没有原生 Vulkan 驱动的系统上，需要通过
//         MoltenVK 这样的兼容层，把 Vulkan API 调用“翻译”成 Apple 的 Metal API
//         才能运行
//         extensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
// #elif defined(BOO_PLATFORM_ANDROID)
//         // VK_KHR_ANDROID_SURFACE_EXTENSION_NAME 是一个 Vulkan
//         实例扩展，它的核心作用是将 Android 的原生窗口（ANativeWindow）转换成
//         Vulkan 可以使用的抽象窗口表面（VkSurfaceKHR）
//         extensions.push_back(VK_KHR_ANDROID_SURFACE_EXTENSION_NAME); //
//         windows renderdoc 报错
//         extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);         //
//         windows renderdoc 报错
// #elif defined(BOO_PLATFORM_HARMONYOS)
//         // HarmonyOS 和其他平台不需要此标识
//         extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
//         extensions.push_back(VK_OHOS_SURFACE_EXTENSION_NAME);
// #elif defined(BOO_PLATFORM_LINUX)
//         extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
//         extensions.push_back(VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME);
// #endif
//         return extensions;
//     }
