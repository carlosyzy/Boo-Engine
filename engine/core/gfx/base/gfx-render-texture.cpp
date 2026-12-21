#include "gfx-render-texture.h"
#include "log.h"
#include "../gfx-device.h"
#include "./gfx-texture.h"
#include "./gfx-render-pass.h"
#include "../renderer/gfx-renderer.h"

namespace BooGfx
{

    GfxRenderTexture::GfxRenderTexture(std::string uuid, GfxDevice *device, GfxRenderer *renderer) : _uuid(uuid), _device(device), _renderer(renderer), _pass(nullptr)
    {
        this->_uuid = uuid;
        this->_colorUuid = uuid + "_color";
        this->_depthUuid = uuid + "_depth";
        this->_colorTexture = new GfxTexture(this->_colorUuid, this->_device);
        this->_depthTexture = new GfxTexture(this->_depthUuid, this->_device);
        this->_framebuffer = VK_NULL_HANDLE;
        this->_commandBuffer = VK_NULL_HANDLE;
        this->_renderer->addTexture(this->_colorUuid, this->_colorTexture);
        this->_renderer->addTexture(this->_depthUuid, this->_depthTexture);
        this->_cleanFlag = false;
    }
    void GfxRenderTexture::create(GfxRenderPass *pass, int width, int height)
    {
        this->_pass = pass;
        this->_width = width < 10 ? (uint32_t)10 : (uint32_t)width;
        this->_height = height < 10 ? (uint32_t)10 : (uint32_t)height;
        if (this->_pass == nullptr)
        {
            LOGE("[BooGfx:GfxRenderTexture]::Constructor failed: render pass is null %s", this->_uuid.c_str());
            return;
        }
        this->_createTextures();
        this->_createFrameBuffer();
        this->_createCommandBuffer();
    }
    /**
     * @brief 创建渲染纹理的颜色贴图和深度贴图
     */
    void GfxRenderTexture::_createTextures()
    {
        // 创建颜色贴图
        VkFormat format = this->_device->getSwapChainImageFormat();
        this->_colorTexture->create(this->_width, this->_height, 4, GfxTextureType::_STATIC, format);
        this->_colorTexture->createImage(
            VK_IMAGE_TILING_OPTIMAL,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT, /* // 可作为纹理采样 */
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            VK_SAMPLE_COUNT_1_BIT);
        this->_colorTexture->createImageView(
            VK_IMAGE_ASPECT_COLOR_BIT);
        this->_colorTexture->crateImageSampler();
        // 深度贴图
        this->_depthTexture->create(this->_width, this->_height, 4, GfxTextureType::_STATIC, VK_FORMAT_D32_SFLOAT_S8_UINT);
        this->_depthTexture->createImage(
            VK_IMAGE_TILING_OPTIMAL,
            VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            VK_SAMPLE_COUNT_1_BIT);
        this->_depthTexture->createImageView(
            VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT); // 包含深度和模板aspect
        this->_depthTexture->crateImageSampler();
        // ✅ 初始化纹理：转换布局并清除为透明黑色
        this->_initializeRenderTexture();
    }
    /**
     * @brief 初始化渲染纹理：清除为透明黑色
     */
    void GfxRenderTexture::_initializeRenderTexture()
    {
        // 创建一次性命令缓冲区
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = this->_device->getCommandPool();
        allocInfo.commandBufferCount = 1;

        VkCommandBuffer commandBuffer;
        this->_device->vkAllocateCommandBuffers(&allocInfo, &commandBuffer);

        // 开始记录命令
        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        this->_device->vkBeginCommandBuffer(commandBuffer, &beginInfo);

        // 1. 转换颜色纹理布局: UNDEFINED -> TRANSFER_DST_OPTIMAL
        VkImageMemoryBarrier barrier1{};
        barrier1.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier1.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        barrier1.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        barrier1.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier1.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier1.image = this->_colorTexture->getImage();
        barrier1.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier1.subresourceRange.baseMipLevel = 0;
        barrier1.subresourceRange.levelCount = 1;
        barrier1.subresourceRange.baseArrayLayer = 0;
        barrier1.subresourceRange.layerCount = 1;
        barrier1.srcAccessMask = 0;
        barrier1.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

        this->_device->vkCmdPipelineBarrier(commandBuffer,
                                            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                            0, 0, nullptr, 0, nullptr, 1, &barrier1);

        // 2. 清除颜色纹理为透明黑色
        VkClearColorValue clearColor = {{0.0f, 0.0f, 0.0f, 0.0f}};
        VkImageSubresourceRange range{};
        range.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        range.baseMipLevel = 0;
        range.levelCount = 1;
        range.baseArrayLayer = 0;
        range.layerCount = 1;

        this->_device->vkCmdClearColorImage(commandBuffer, this->_colorTexture->getImage(),
                                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clearColor, 1, &range);

        // 3. 转换颜色纹理布局: TRANSFER_DST_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL
        VkImageMemoryBarrier barrier2{};
        barrier2.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier2.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        barrier2.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        barrier2.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier2.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier2.image = this->_colorTexture->getImage();
        barrier2.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier2.subresourceRange.baseMipLevel = 0;
        barrier2.subresourceRange.levelCount = 1;
        barrier2.subresourceRange.baseArrayLayer = 0;
        barrier2.subresourceRange.layerCount = 1;
        barrier2.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier2.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

        this->_device->vkCmdPipelineBarrier(commandBuffer,
                                            VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                                            0, 0, nullptr, 0, nullptr, 1, &barrier2);

        // // 结束命令记录
        this->_device->vkEndCommandBuffer(commandBuffer);

        // 提交并等待完成
        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        this->_device->vkQueueSubmit(this->_device->getGraphicsQueue(), 1, &submitInfo, VK_NULL_HANDLE);
        this->_device->vkQueueWaitIdle(this->_device->getGraphicsQueue());

        // 清理命令缓冲区
        this->_device->vkFreeCommandBuffers(this->_device->getCommandPool(), 1, &commandBuffer);
    }

    void GfxRenderTexture::_createFrameBuffer()
    {
        std::vector<VkImageView> attachments = {
            this->_colorTexture->getImageView(),
            this->_depthTexture->getImageView()};
        VkFramebufferCreateInfo framebufferInfo = {};
        framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass = this->_pass->getVKRenderPass();
        framebufferInfo.attachmentCount = attachments.size();
        framebufferInfo.pAttachments = attachments.data();
        framebufferInfo.width = this->_width;
        framebufferInfo.height = this->_height;
        framebufferInfo.layers = 1;
        VkResult result = this->_device->vkCreateFramebuffer(&framebufferInfo, nullptr, &this->_framebuffer);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderTexture]::Failed to create framebuffer %s", this->_uuid.c_str());
            return;
        }
    }
    const std::string &GfxRenderTexture::getUuid() const
    {
        return this->_uuid;
    }

    void GfxRenderTexture::_createCommandBuffer()
    {
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.commandPool = this->_device->getCommandPool();
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandBufferCount = 1;
        VkResult result = this->_device->vkAllocateCommandBuffers(&allocInfo, &this->_commandBuffer);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRenderTexture]::Failed to allocate command buffers %s", this->_uuid.c_str());
            return;
        }
    }

    void GfxRenderTexture::resize(uint32_t width, uint32_t height)
    {
        if (this->_width == width && this->_height == height)
            return;
        this->_width = width < 10 ? (uint32_t)10 : (uint32_t)width;
        this->_height = height < 10 ? (uint32_t)10 : (uint32_t)height;
        this->_cleanFlag = true;
    }
    void GfxRenderTexture::clean() {
        this->_device->vkDestroyFramebuffer(this->_framebuffer, nullptr);
        this->_framebuffer = VK_NULL_HANDLE;
        this->_device->vkFreeCommandBuffers(this->_device->getCommandPool(), 1, &this->_commandBuffer);
        this->_commandBuffer = VK_NULL_HANDLE;
        this->_colorTexture->destroy();
        this->_depthTexture->destroy();
    }
    void GfxRenderTexture::reset()
    {
        this->_createTextures();
        this->_createFrameBuffer();
        this->_createCommandBuffer();
        this->_cleanFlag = false;
    }
    void GfxRenderTexture::frameRendererBefore()
    {
        if (!this->_cleanFlag)
            return;
        this->_createTextures();
        this->_createFrameBuffer();
        this->_createCommandBuffer();
        this->_cleanFlag = false;
    }
    GfxTexture *GfxRenderTexture::getColorTexture()
    {
        return this->_colorTexture;
    }
    VkFramebuffer &GfxRenderTexture::getFramebuffer()
    {
        return this->_framebuffer;
    }
    VkCommandBuffer &GfxRenderTexture::getCommandBuffer()
    {
        return this->_commandBuffer;
    }
    const uint32_t &GfxRenderTexture::getWidth() const
    {
        return this->_width;
    }
    const uint32_t &GfxRenderTexture::getHeight() const
    {
        return this->_height;
    }
    bool GfxRenderTexture::saveToFile(std::string filePath)
    {
        if (this->_colorTexture != nullptr)
        {
            return this->_colorTexture->saveToFile(filePath);
        }
    }
    void GfxRenderTexture::destroy()
    {
        this->_renderer->destroyTexture(this->_colorTexture);
        this->_renderer->destroyTexture(this->_depthTexture);
        this->_colorTexture = nullptr;
        this->_depthTexture == nullptr;
        this->_device->vkDestroyFramebuffer(this->_framebuffer, nullptr);
        this->_framebuffer = VK_NULL_HANDLE;
        this->_device->vkFreeCommandBuffers(this->_device->getCommandPool(), 1, &this->_commandBuffer);
        this->_commandBuffer = VK_NULL_HANDLE;
    }
    GfxRenderTexture::~GfxRenderTexture()
    {
    }
}