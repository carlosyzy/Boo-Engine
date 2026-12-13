#pragma once
#include "log.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <cstdint>
#include <unordered_map>
#include <sstream>
#include "core/gfx/base/gfx-type.h"
class Android;
class MacOS;
class Windows;
class HarmonyOS;

namespace BooGfx
{
    struct VulkanVersion
    {
        uint32_t major;
        uint32_t minor;
        uint32_t patch;
    };

    // 查询并记录交换链支持的细节
    struct SwapChainSupportDetails
    {
        VkSurfaceCapabilitiesKHR capabilities;      /* // 基础表面特性 */
        std::vector<VkSurfaceFormatKHR> formats;    /* // 像素格式、色彩空间 */
        std::vector<VkPresentModeKHR> presentModes; /* // 可用的呈现模式 */
    };
    struct QueueFamilyIndices
    {
        /* // 支持图像绘制的队列 */
        int  graphicsFamily = -1;
        /* // 支持图形呈现的队列 */
        int  presentFamily = -1;
        bool isComplete()
        {
            return (graphicsFamily >= 0) && (presentFamily >= 0);
        }
    };
    enum GfxDeviceErrorCode
    {
        GFX_DEVICE_ERROR_NONE = 0,
        GFX_DEVICE_ERROR_INVALID_LIB = 1,              // Vulkan库加载失败
        GFX_DEVICE_ERROR_INVALID_DRIVER_VERSION = 2,   // Vulkan驱动版本过低
        GFX_DEVICE_ERROR_INVALID_VULKAN_INSTANCE = 3,  // Vulkan实例创建失败
        GFX_DEVICE_ERROR_INVALID_SURFACE = 4,          // Vulkan表面创建失败
        GFX_DEVICE_ERROR_INVALID_PHYSICAL_DEVICE = 5,  // Vulkan物理设备创建失败
        GFX_DEVICE_ERROR_INVALID_LOGICAL_DEVICE = 6,   // Vulkan逻辑设备创建失败
        GFX_DEVICE_ERROR_INVALID_COMMAND_POOL = 7,     // Vulkan命令池创建失败
        GFX_DEVICE_ERROR_INVALID_SWAP_CHAIN = 8,       // Vulkan交换链创建失败
        GFX_DEVICE_ERROR_CREATE_IMAGE_VIEW_FAILED = 9, // Vulkan图像视图创建失败
    };
    class GfxDevice
    {
    private:
        // ========== Vulkan Instance Commands (via vkGetInstanceProcAddr) ==========
        PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr;
        PFN_vkGetDeviceProcAddr _vkGetDeviceProcAddr;
        PFN_vkEnumerateInstanceVersion _vkEnumerateInstanceVersion;
        PFN_vkCreateInstance _vkCreateInstance;
        PFN_vkEnumeratePhysicalDevices _vkEnumeratePhysicalDevices;
        PFN_vkEnumerateDeviceExtensionProperties _vkEnumerateDeviceExtensionProperties;
        PFN_vkCreateDevice _vkCreateDevice;
        PFN_vkGetPhysicalDeviceQueueFamilyProperties _vkGetPhysicalDeviceQueueFamilyProperties;
        PFN_vkGetPhysicalDeviceSurfaceSupportKHR _vkGetPhysicalDeviceSurfaceSupportKHR;
        PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR _vkGetPhysicalDeviceSurfaceCapabilitiesKHR;
        PFN_vkGetPhysicalDeviceSurfaceFormatsKHR _vkGetPhysicalDeviceSurfaceFormatsKHR;
        PFN_vkGetPhysicalDeviceSurfacePresentModesKHR _vkGetPhysicalDeviceSurfacePresentModesKHR;
        PFN_vkGetPhysicalDeviceMemoryProperties _vkGetPhysicalDeviceMemoryProperties;
        PFN_vkDestroySurfaceKHR _vkDestroySurfaceKHR;

#if defined(BOO_PLATFORM_HARMONYOS)
        PFN_vkCreateSurfaceOHOS _vkCreateSurfaceOHOS;
#elif defined(BOO_PLATFORM_ANDROID)
        PFN_vkCreateAndroidSurfaceKHR _vkCreateAndroidSurfaceKHR;
#endif
        void _vulkanInitInstance();

        // ========== Vulkan Device Commands (via vkGetDeviceProcAddr) ==========
        // Queue Operations
        PFN_vkGetDeviceQueue _vkGetDeviceQueue;
        PFN_vkQueueSubmit _vkQueueSubmit;
        PFN_vkQueueWaitIdle _vkQueueWaitIdle;
        PFN_vkQueuePresentKHR _vkQueuePresentKHR;
        PFN_vkDeviceWaitIdle _vkDeviceWaitIdle;

        // Command Pool
        PFN_vkCreateCommandPool _vkCreateCommandPool;

        // Swapchain
        PFN_vkCreateSwapchainKHR _vkCreateSwapchainKHR;
        PFN_vkDestroySwapchainKHR _vkDestroySwapchainKHR;
        PFN_vkGetSwapchainImagesKHR _vkGetSwapchainImagesKHR;
        PFN_vkAcquireNextImageKHR _vkAcquireNextImageKHR;

        // Image View
        PFN_vkCreateImageView _vkCreateImageView;
        PFN_vkDestroyImageView _vkDestroyImageView;

        // Synchronization (Semaphore & Fence)
        PFN_vkCreateSemaphore _vkCreateSemaphore;
        PFN_vkDestroySemaphore _vkDestroySemaphore;
        PFN_vkCreateFence _vkCreateFence;
        PFN_vkDestroyFence _vkDestroyFence;
        PFN_vkWaitForFences _vkWaitForFences;
        PFN_vkResetFences _vkResetFences;
        PFN_vkGetFenceStatus _vkGetFenceStatus;

        // Framebuffer
        PFN_vkCreateFramebuffer _vkCreateFramebuffer;
        PFN_vkDestroyFramebuffer _vkDestroyFramebuffer;

        // Render Pass
        PFN_vkCreateRenderPass _vkCreateRenderPass;
        PFN_vkDestroyRenderPass _vkDestroyRenderPass;

        // Command Buffer
        PFN_vkAllocateCommandBuffers _vkAllocateCommandBuffers;
        PFN_vkFreeCommandBuffers _vkFreeCommandBuffers;
        PFN_vkBeginCommandBuffer _vkBeginCommandBuffer;
        PFN_vkEndCommandBuffer _vkEndCommandBuffer;
        PFN_vkResetCommandBuffer _vkResetCommandBuffer;

        // Shader Module
        PFN_vkCreateShaderModule _vkCreateShaderModule;
        PFN_vkDestroyShaderModule _vkDestroyShaderModule;

        // Pipeline Layout & Pipeline
        PFN_vkCreatePipelineLayout _vkCreatePipelineLayout;
        PFN_vkDestroyPipelineLayout _vkDestroyPipelineLayout;
        PFN_vkCreateGraphicsPipelines _vkCreateGraphicsPipelines;
        PFN_vkDestroyPipeline _vkDestroyPipeline;

        // Buffer & Memory
        PFN_vkCreateBuffer _vkCreateBuffer;
        PFN_vkDestroyBuffer _vkDestroyBuffer;
        PFN_vkBindBufferMemory _vkBindBufferMemory;
        PFN_vkGetBufferMemoryRequirements _vkGetBufferMemoryRequirements;
        PFN_vkAllocateMemory _vkAllocateMemory;
        PFN_vkFreeMemory _vkFreeMemory;
        PFN_vkMapMemory _vkMapMemory;
        PFN_vkUnmapMemory _vkUnmapMemory;
        PFN_vkFlushMappedMemoryRanges _vkFlushMappedMemoryRanges;

        // Image
        PFN_vkCreateImage _vkCreateImage;
        PFN_vkDestroyImage _vkDestroyImage;
        PFN_vkGetImageMemoryRequirements _vkGetImageMemoryRequirements;
        PFN_vkBindImageMemory _vkBindImageMemory;
        PFN_vkCreateSampler _vkCreateSampler;
        PFN_vkDestroySampler _vkDestroySampler;
        PFN_vkCmdPipelineBarrier _vkCmdPipelineBarrier;
        PFN_vkCmdCopyBufferToImage _vkCmdCopyBufferToImage;
        PFN_vkCmdClearColorImage _vkCmdClearColorImage;
        PFN_vkCmdCopyImageToBuffer _vkCmdCopyImageToBuffer;
        // Descriptor Set Layout
        PFN_vkCreateDescriptorSetLayout _vkCreateDescriptorSetLayout;
        PFN_vkDestroyDescriptorSetLayout _vkDestroyDescriptorSetLayout;
        // Descriptor Pool
        PFN_vkCreateDescriptorPool _vkCreateDescriptorPool;
        PFN_vkDestroyDescriptorPool _vkDestroyDescriptorPool;
        // Descriptor Set
        PFN_vkAllocateDescriptorSets _vkAllocateDescriptorSets;
        PFN_vkFreeDescriptorSets _vkFreeDescriptorSets;

        // Command Recording
        PFN_vkCmdCopyBuffer _vkCmdCopyBuffer;
        PFN_vkCmdBeginRenderPass _vkCmdBeginRenderPass;
        PFN_vkCmdEndRenderPass _vkCmdEndRenderPass;
        PFN_vkCmdBindPipeline _vkCmdBindPipeline;
        PFN_vkCmdSetStencilReference _vkCmdSetStencilReference;
        PFN_vkCmdSetStencilCompareMask _vkCmdSetStencilCompareMask;
        PFN_vkCmdSetStencilWriteMask _vkCmdSetStencilWriteMask;
        PFN_vkCmdSetViewport _vkCmdSetViewport;
        PFN_vkCmdSetScissor _vkCmdSetScissor;
        PFN_vkCmdPushConstants _vkCmdPushConstants;
        PFN_vkCmdBindVertexBuffers _vkCmdBindVertexBuffers;
        PFN_vkCmdBindIndexBuffer _vkCmdBindIndexBuffer;
        PFN_vkCmdDrawIndexed _vkCmdDrawIndexed;
       

        // Bindless Texture
        PFN_vkUpdateDescriptorSets _vkUpdateDescriptorSets;
        PFN_vkCmdBindDescriptorSets _vkCmdBindDescriptorSets;

        void _vulkanInitDevice();


        VkDebugUtilsMessengerEXT _debugMessenger;
        static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType,
            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData)
        {
            if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
            LOGE("[BooGfx:GfxDevice]::%s", pCallbackData->pMessage);
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
            LOGW("[BooGfx:GfxDevice]::%s", pCallbackData->pMessage);
            return VK_FALSE;
        }
    private:
        int _viewWidth;
        int _viewHeight;
        GfxDeviceErrorCode _errorCode;
        /**
         * @brief Vulkan实例句柄
         */
        VkInstance _vkinstance;
        /**
         * @brief Vulkan表面句柄
         *  用于显示的窗口句柄
         */
        VkSurfaceKHR _surface;
        /**
         * @brief Vulkan物理设备句柄
         *  用于渲染的物理设备句柄
         */
        VkPhysicalDevice _physicalDevice;
        void _initPhysicalDevice();
        bool _isDeviceSuitable(VkPhysicalDevice device);
        bool _checkDeviceExtensionSupport(VkPhysicalDevice device);
        /**
         * @brief 逻辑设备句柄
         */
        VkDevice _vkdevice;
        /**
         * 用来存储逻辑设备的图形呈现队列句柄
         */
        VkQueue _presentQueue;
        /**
         * 用来存储逻辑设备的图像绘制队列句柄
         */
        VkQueue _graphicsQueue;
        void _createLogicalDevice();
        /**
         * @brief 命令池
         */
        VkCommandPool _commandPool;
        void _createCommandPool();
        /**
         * @brief 交换链
         * 本质上是一个等待被呈现在屏幕上的图像队列
         * 程序会在图像上进行绘制，然后再将其返回到队列中
         * Swap Chain的一般目的是使图像的呈现与屏幕的刷新率同步
         */
        std::vector<VkImage> _swapChainImages;
        VkFormat _swapChainImageFormat;
        VkExtent2D _swapChainExtent;
        VkSwapchainKHR _swapChain;
        // brief  交换链表面格式
        VkSurfaceFormatKHR _chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats);
        // brief  交换链呈现模式
        VkPresentModeKHR _chooseSwapPresentMode(const std::vector<VkPresentModeKHR> &availablePresentModes);
        // brief  交换链图像扩展
        VkExtent2D _chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities);
        void _createSwapChainKHR();
        void _cleanSwapChainKHR();

        /**
         * @brief 交换链图像视图
         * 为了在PipeLine中使用任何VkImage，包括Swap Chain中的那些Image，
         * 我们必须创建一个VkImageView对象。ImageView实际上是对图像的一种观察。
         * 它描述了如何访问图像以及访问图像的哪一部分，我们必须通过ImageView来能够读取Image
         */
        std::vector<VkImageView> _swapChainImageViews;
        void _createImageViews();
        void _cleanImageViews();

        /**
         * 表示 交换链图像已经准备好可以被渲染。
         * vkAcquireNextImageKHR
         * 在 vkQueueSubmit() 中作为 等待条件（告诉 GPU："必须等图像准备好了才能开始渲染"）
         */
        std::vector<VkSemaphore> _imageAvailableSemaphores;
        /**
         * 表示 当前帧的渲染已经完成。
         * 由 vkQueueSubmit() 提交的命令执行完成后触发
         * 在 vkQueuePresentKHR() 中作为 等待条件（告诉 GPU："必须等渲染完成了才能显示"）
         */
        std::vector<VkSemaphore> _renderFinishedSemaphores;
        /**
         * 帧飞行栅栏
         * 表示 整个帧的 GPU 工作（提交的命令）是否完成。
         * vkQueueSubmit()
         * 通过 vkWaitForFences() 让 CPU 等待 GPU 完成工作
         * 通过 vkResetFences() 重置状态供下一帧使用
         */
        std::vector<VkFence> _inFlightFences;
        /**
         * 图像占用栅栏
         * 跟踪 每个交换链图像正在被哪一帧使用（防止多帧同时写同一图像
         * 数组大小 = 交换链图像数量
         * 当 vkAcquireNextImageKHR() 获取图像时，检查并关联当前帧的栅栏
         */
        std::vector<VkFence> _imagesInFlight;
        void _createSyncObjects();
        void _cleanSyncObjects();

        /**
         * @brief 当前帧索引
         */
        size_t _currentFrame = 0;

        QueueFamilyIndices _findQueueFamilies(VkPhysicalDevice device);
        SwapChainSupportDetails _querySwapChainSupport(VkPhysicalDevice device);

    private:
        void _initVersion();
//         void _createInstance();
//         std::vector<const char *> _getRequiredExtensions();
// #if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
//         void _createSurface(GLFWwindow *window);
// #elif defined(BOO_PLATFORM_ANDROID)
//         void _createSurface(ANativeWindow *nativeWindow);
// #elif defined(BOO_PLATFORM_HARMONYOS)
//         void _createSurface(OHNativeWindow *nativeWindow);
// #endif

    public:
        GfxDevice();
        void init(PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr, VkInstance vkInstance);
// #if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
//         void createVulkanSurface(GLFWwindow *window, int width, int height);
// #elif defined(BOO_PLATFORM_ANDROID)
// 		void createVulkanSurface(ANativeWindow *nativeWindow, int width, int height);
// #elif defined(BOO_PLATFORM_HARMONYOS)  
//         void createVulkanSurface(OHNativeWindow *nativeWindow, int width, int height);
// #endif
        void setSurface(VkSurfaceKHR surface,int width,int height);
        void destroySurface();
        void resize(int width, int height);
        void cleanSwapChain();
        void resetSwapChain();
        void waitDeviceIdle();
        bool getSwapchainKHRReady();
        void frameFencesPrepare();

        VkResult frameAcquireNextImage(uint32_t *imageIndex);
        void frameWaitImageInUse(uint32_t imageIndex);
        void frameSubmitCommands(uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers);
        VkResult framePresentFrame(uint32_t imageIndex);
        void frameFencesComplete();
        VkSwapchainKHR getSwapchainKHR();
        VkExtent2D getSwapChainExtent();
        VkFormat getSwapChainImageFormat();
        std::vector<VkImageView> &getSwapChainImageViews();
        VkCommandPool getCommandPool();
        VkQueue getGraphicsQueue();
        VkQueue getPresentQueue();

        VkResult createBuffer0(VkBufferUsageFlags usageFlags, VkDeviceSize bufferSize, VkBuffer *buffer, VkDeviceMemory *memory, void **bufferMapped);
        VkResult createBuffer1(VkBufferUsageFlags usageFlags, VkMemoryPropertyFlags memoryPropertyFlags, VkBuffer *buffer, VkDeviceMemory *memory, VkDeviceSize size, const void *data = nullptr);
        void copyBuffer(VkBuffer src, VkBuffer dst, VkDeviceSize size);
        uint32_t getMemoryTypeIndex(uint32_t typeBits, VkMemoryPropertyFlags properties);

        // ========== Vulkan Device Commands (Standard Naming) ==========
        // 以下函数命名和参数完全和 Vulkan 官方 API 一致

        // Queue Operations
        void vkGetDeviceQueue(uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue *pQueue);
        VkResult vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo *pSubmits, VkFence fence);
        VkResult vkQueueWaitIdle(VkQueue queue);
        VkResult vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR *pPresentInfo);

        // Command Pool Operations
        VkResult vkCreateCommandPool(const VkCommandPoolCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkCommandPool *pCommandPool);

        // Swapchain Operations
        VkResult vkCreateSwapchainKHR(const VkSwapchainCreateInfoKHR *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkSwapchainKHR *pSwapchain);
        void vkDestroySwapchainKHR(VkSwapchainKHR swapchain, const VkAllocationCallbacks *pAllocator);
        VkResult vkGetSwapchainImagesKHR(VkSwapchainKHR swapchain, uint32_t *pSwapchainImageCount, VkImage *pSwapchainImages);
        VkResult vkAcquireNextImageKHR(VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t *pImageIndex);

        // Image View Operations
        VkResult vkCreateImageView(const VkImageViewCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkImageView *pView);
        void vkDestroyImageView(VkImageView imageView, const VkAllocationCallbacks *pAllocator);

        // Synchronization Primitives
        VkResult vkCreateSemaphore(const VkSemaphoreCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkSemaphore *pSemaphore);
        void vkDestroySemaphore(VkSemaphore semaphore, const VkAllocationCallbacks *pAllocator);
        VkResult vkCreateFence(const VkFenceCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkFence *pFence);
        void vkDestroyFence(VkFence fence, const VkAllocationCallbacks *pAllocator);
        VkResult vkWaitForFences(uint32_t fenceCount, const VkFence *pFences, VkBool32 waitAll, uint64_t timeout);
        VkResult vkResetFences(uint32_t fenceCount, const VkFence *pFences);
        VkResult vkGetFenceStatus(VkFence fence);

        // Framebuffer Operations
        VkResult vkCreateFramebuffer(const VkFramebufferCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkFramebuffer *pFramebuffer);
        void vkDestroyFramebuffer(VkFramebuffer framebuffer, const VkAllocationCallbacks *pAllocator);

        // Render Pass Operations
        VkResult vkCreateRenderPass(const VkRenderPassCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkRenderPass *pRenderPass);
        void vkDestroyRenderPass(VkRenderPass renderPass, const VkAllocationCallbacks *pAllocator);

        // Command Buffer Operations
        VkResult vkAllocateCommandBuffers(const VkCommandBufferAllocateInfo *pAllocateInfo, VkCommandBuffer *pCommandBuffers);
        void vkFreeCommandBuffers(VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer *pCommandBuffers);
        VkResult vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo *pBeginInfo);
        VkResult vkEndCommandBuffer(VkCommandBuffer commandBuffer);
        VkResult vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags);

        // Shader Module Operations
        VkResult vkCreateShaderModule(const VkShaderModuleCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkShaderModule *pShaderModule);
        void vkDestroyShaderModule(VkShaderModule shaderModule, const VkAllocationCallbacks *pAllocator);

        // Pipeline Layout Operations
        VkResult vkCreatePipelineLayout(const VkPipelineLayoutCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkPipelineLayout *pPipelineLayout);
        void vkDestroyPipelineLayout(VkPipelineLayout pipelineLayout, const VkAllocationCallbacks *pAllocator);

        // Graphics Pipeline Operations
        VkResult vkCreateGraphicsPipelines(VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo *pCreateInfos, const VkAllocationCallbacks *pAllocator, VkPipeline *pPipelines);
        void vkDestroyPipeline(VkPipeline pipeline, const VkAllocationCallbacks *pAllocator);

        // Buffer Operations
        VkResult vkCreateBuffer(const VkBufferCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkBuffer *pBuffer);
        void vkDestroyBuffer(VkBuffer buffer, const VkAllocationCallbacks *pAllocator);
        VkResult vkBindBufferMemory(VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset);
        void vkGetBufferMemoryRequirements(VkBuffer buffer, VkMemoryRequirements *pMemoryRequirements);

        // Memory Operations
        VkResult vkAllocateMemory(const VkMemoryAllocateInfo *pAllocateInfo, const VkAllocationCallbacks *pAllocator, VkDeviceMemory *pMemory);
        void vkFreeMemory(VkDeviceMemory memory, const VkAllocationCallbacks *pAllocator);
        VkResult vkMapMemory(VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void **ppData);
        void vkUnmapMemory(VkDeviceMemory memory);
        VkResult vkFlushMappedMemoryRanges(uint32_t memoryRangeCount, const VkMappedMemoryRange *pMemoryRanges);

        // Image Operations
        VkResult vkCreateImage(const VkImageCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkImage *pImage);
        void vkDestroyImage(VkImage image, const VkAllocationCallbacks *pAllocator);
        void vkGetImageMemoryRequirements(VkImage image, VkMemoryRequirements *pMemoryRequirements);
        VkResult vkBindImageMemory(VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset);
        VkResult vkCreateSampler(const VkSamplerCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkSampler *pSampler);
        void vkDestroySampler(VkSampler sampler, const VkAllocationCallbacks *pAllocator);
        void vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier *pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier *pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier *pImageMemoryBarriers);
        void vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy *pRegions);
        void vkCmdClearColorImage(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout imageLayout, const VkClearColorValue *pColor, uint32_t rangeCount, const VkImageSubresourceRange *pRanges);
        void vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy *pRegions);

        // Command Recording
        void vkCmdCopyBuffer(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferCopy *pRegions);
        void vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo *pRenderPassBegin, VkSubpassContents contents);
        void vkCmdEndRenderPass(VkCommandBuffer commandBuffer);
        void vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline);
        void vkCmdSetStencilReference(VkCommandBuffer commandBuffer,VkStencilFaceFlags faceMask,uint32_t reference);
        void vkCmdSetStencilCompareMask(VkCommandBuffer commandBuffer,VkStencilFaceFlags faceMask,uint32_t compareMask);
        void vkCmdSetStencilWriteMask(VkCommandBuffer commandBuffer,VkStencilFaceFlags faceMask,uint32_t writeMask);
        void vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport *pViewports);
        void vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D *pScissors);
        void vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer *pBuffers, const VkDeviceSize *pOffsets);
        void vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType);
        void vkCmdPushConstants(VkCommandBuffer commandBuffer,VkPipelineLayout layout,VkShaderStageFlags stageFlags,uint32_t offset, uint32_t size, const void *pValues);
        void vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance);

        // Descriptor Set Layout
        VkResult vkCreateDescriptorSetLayout(const VkDescriptorSetLayoutCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkDescriptorSetLayout *pSetLayout);
        void vkDestroyDescriptorSetLayout(VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks *pAllocator);
        // Descriptor Pool
        VkResult vkCreateDescriptorPool(const VkDescriptorPoolCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator, VkDescriptorPool *pPool);
        void vkDestroyDescriptorPool(VkDescriptorPool descriptorPool, const VkAllocationCallbacks *pAllocator);
        // Descriptor Set
        VkResult vkAllocateDescriptorSets(const VkDescriptorSetAllocateInfo *pAllocateInfo, VkDescriptorSet *pDescriptorSets);
        void vkFreeDescriptorSets(VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet *pDescriptorSets);
        // Bindless Texture
        void vkUpdateDescriptorSets(uint32_t descriptorWriteCount, const VkWriteDescriptorSet *pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet *pDescriptorCopies);
        void vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet *pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t *pDynamicOffsets);
        // Device Operations
        VkResult vkDeviceWaitIdle();

        ~GfxDevice();
    };
}