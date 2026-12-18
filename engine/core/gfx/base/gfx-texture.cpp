#include "gfx-texture.h"
#include "log.h"
#include "../gfx-device.h"
#include "libs/include/stb/stb_image_write.h"
namespace BooGfx
{

    // 主要用于创建附件贴图
    GfxTexture::GfxTexture(std::string uuid, GfxDevice *device)
    {
        this->_uuid = uuid;
        this->_device = device;
    }
    void GfxTexture::create(uint32_t width, uint32_t height, uint32_t channels, GfxTextureType textureType, VkFormat format)
    {
        this->_width = width;
        this->_height = height;
        this->_channels = channels;
        this->_textureType = textureType;
        this->_format = format;
    }
    void GfxTexture::create(uint32_t width, uint32_t height, uint32_t channels, GfxTextureType textureType, VkFormat format, const std::vector<uint8_t> *pixels)
    {
        this->_width = width;
        this->_height = height;
        this->_channels = channels;
        this->_textureType = textureType;
        this->_format = format;
        this->_pixels = *pixels;
        /*  // 创建纹理图像 */
        this->createImage(VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, VK_SAMPLE_COUNT_1_BIT);
        this->createImageView(VK_IMAGE_ASPECT_COLOR_BIT);
        this->crateImageSampler();
        this->_updateTextureData();
        if (this->_textureType == GfxTextureType::_STATIC)
        {
            this->_clearPixels(); // 静态纹理资源释放内存
        }
    }
    void GfxTexture::createImage(VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkSampleCountFlagBits samples)
    {
        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent.width = this->_width;
        imageInfo.extent.height = this->_height;
        imageInfo.extent.depth = 1;
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.format = this->_format;
        imageInfo.tiling = tiling;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageInfo.usage = usage;
        imageInfo.samples = samples;
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imageInfo.flags = 0;
        VkResult result = this->_device->vkCreateImage(&imageInfo, nullptr, &this->_textureImage);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxTexture]::Failed to create image");
            return;
        }
        VkMemoryRequirements memRequirements;
        this->_device->vkGetImageMemoryRequirements(this->_textureImage, &memRequirements);
        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = this->_device->getMemoryTypeIndex(memRequirements.memoryTypeBits, properties);
        result = this->_device->vkAllocateMemory(&allocInfo, nullptr, &this->_textureImageMemory);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxTexture]::Failed to allocate image memory");
            return;
        }
        result = this->_device->vkBindImageMemory(this->_textureImage, this->_textureImageMemory, 0);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxTexture]::Failed to bind image memory");
            return;
        }
    }
    void GfxTexture::createImageView(VkImageAspectFlags aspectFlags)
    {
        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = this->_textureImage;
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = this->_format;
        viewInfo.subresourceRange.aspectMask = aspectFlags;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;
        if (this->_format == VK_FORMAT_R8_UNORM)
        {
            /* // 单通道纹理的组件映射 */
            viewInfo.components.r = VK_COMPONENT_SWIZZLE_R;
            viewInfo.components.g = VK_COMPONENT_SWIZZLE_R;
            viewInfo.components.b = VK_COMPONENT_SWIZZLE_R;
            viewInfo.components.a = VK_COMPONENT_SWIZZLE_ONE;
        }
        VkResult result = this->_device->vkCreateImageView(&viewInfo, nullptr, &this->_textureImageView);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxTexture]::Failed to create texture image view");
            return;
        }
    }
    void GfxTexture::crateImageSampler()
    {
        VkSamplerCreateInfo samplerInfo{};
        samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        samplerInfo.magFilter = VK_FILTER_LINEAR; /* // VK_FILTER_LINEAR */
        samplerInfo.minFilter = VK_FILTER_LINEAR;
        samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        samplerInfo.anisotropyEnable = VK_FALSE;
        samplerInfo.maxAnisotropy = 1.0f;
        samplerInfo.borderColor = VK_BORDER_COLOR_INT_TRANSPARENT_BLACK;
        samplerInfo.unnormalizedCoordinates = VK_FALSE;
        samplerInfo.compareEnable = VK_FALSE;
        samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
        samplerInfo.minLod = 0.0f;
        samplerInfo.maxLod = 0.0f;
        VkResult result = this->_device->vkCreateSampler(&samplerInfo, nullptr, &this->_textureSampler);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxTexture]::Failed to create texture sampler");
            return;
        }
    }
    void GfxTexture::_updateTextureData()
    {
        /* // 创建暂存缓冲区 */
        VkBuffer stagingBuffer;
        VkDeviceMemory stagingBufferMemory;
        // 计算暂存缓冲区大小
        VkDeviceSize imageSize = this->_width * this->_height * this->_channels;
        // 创建暂存缓冲区
        this->_device->createBuffer1(
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &stagingBuffer,
            &stagingBufferMemory,
            imageSize, nullptr);
        /* // 复制数据到暂存缓冲区 */
        void *data;
        this->_device->vkMapMemory(stagingBufferMemory, 0, imageSize, 0, &data);
        memcpy(data, this->_pixels.data(), static_cast<size_t>(imageSize));
        this->_device->vkUnmapMemory(stagingBufferMemory);

        /* // 转换布局并复制数据
        // VK_IMAGE_LAYOUT_UNDEFINED 待确定 */
        this->_transitionImageLayout(this->_textureImage, this->_format, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        this->_copyBufferToImage(stagingBuffer, this->_textureImage, static_cast<uint32_t>(this->_width), static_cast<uint32_t>(this->_height));
        this->_transitionImageLayout(this->_textureImage, this->_format, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        /*  // 清理暂存资源 */
        this->_device->vkDestroyBuffer(stagingBuffer, nullptr);
        this->_device->vkFreeMemory(stagingBufferMemory, nullptr);
    }

    void GfxTexture::_transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mipLevels)
    {

        VkCommandBuffer commandBuffer = this->_beginSingleTimeCommands();

        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.oldLayout = oldLayout;
        barrier.newLayout = newLayout;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = image;

        // 设置子资源范围
        if (newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
        {
            barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
            if (this->_hasStencilComponent(format))
            {
                barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
            }
        }
        else
        {
            barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        }

        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = mipLevels;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;

        /* // 设置管道阶段和访问掩码 */
        VkPipelineStageFlags sourceStage;
        VkPipelineStageFlags destinationStage;

        if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
        {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        }
        else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
        {
            barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

            sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
            destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        }
        else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
        {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        }
        else
        {
            throw std::invalid_argument("unsupported layout transition!");
        }

        this->_device->vkCmdPipelineBarrier(commandBuffer, sourceStage, destinationStage, 0,
                             0, nullptr, 0, nullptr, 1, &barrier);

        this->_endSingleTimeCommands(commandBuffer);
        // this->_currentLayout = newLayout;
    }

    VkCommandBuffer GfxTexture::_beginSingleTimeCommands()
    {
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = this->_device->getCommandPool();
        allocInfo.commandBufferCount = 1;

        VkCommandBuffer commandBuffer;
        this->_device->vkAllocateCommandBuffers(&allocInfo, &commandBuffer);

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        this->_device->vkBeginCommandBuffer(commandBuffer, &beginInfo);

        return commandBuffer;
    }
    void GfxTexture::_endSingleTimeCommands(VkCommandBuffer commandBuffer)
    {
        this->_device->vkEndCommandBuffer(commandBuffer);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        this->_device->vkQueueSubmit(this->_device->getGraphicsQueue(), 1, &submitInfo, VK_NULL_HANDLE);
        this->_device->vkQueueWaitIdle(this->_device->getGraphicsQueue());

        this->_device->vkFreeCommandBuffers(this->_device->getCommandPool(), 1, &commandBuffer);
    }
    bool GfxTexture::_hasStencilComponent(VkFormat format)
    {
        return format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT;
    }
    void GfxTexture::_copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height)
    {
        VkCommandBuffer commandBuffer = this->_beginSingleTimeCommands();

        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;

        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;

        region.imageOffset = {0, 0, 0};
        region.imageExtent = {width, height, 1};

        this->_device->vkCmdCopyBufferToImage(commandBuffer, buffer, image,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

        this->_endSingleTimeCommands(commandBuffer);
    }
    void GfxTexture::setPixel(uint32_t x, uint32_t y, std::vector<uint8_t> pixel)
    {
        if (this->_textureType == GfxTextureType::_STATIC)
        {
            LOGW("[BooGfx:GfxTexture]::Cannot set pixel: texture is static");
            return;
        }
        this->_changeFlag++;
        if (this->_channels != pixel.size())
        {
            LOGW("[BooGfx:GfxTexture]::Cannot set pixel: size does not match texture channels");
            return;
        }
        size_t pixelIndex = (y * this->_width + x) * this->_channels;
        for (size_t i = 0; i < this->_channels; i++)
        {
            this->_pixels[pixelIndex + i] = pixel[i];
        }
    }
    void GfxTexture::updateData()
    {

        if (this->_changeFlag == 0)
        {
            return;
        }
        this->_changeFlag = 0;
        if (this->_textureType == GfxTextureType::_STATIC)
        {
            return;
        }
        this->_updateTextureData();
    }
    VkImage GfxTexture::getImage()
    {
        return this->_textureImage;
    }
    VkImageView GfxTexture::getImageView()
    {
        return this->_textureImageView;
    }
    VkSampler GfxTexture::getSampler()
    {
        return this->_textureSampler;
    }
    std::string GfxTexture::getUuid()
    {
        return this->_uuid;
    }
    void GfxTexture::_clearPixels()
    {
        this->_pixels.clear();
        this->_pixels.shrink_to_fit(); // 释放内存
    }
    bool GfxTexture::saveToFile(std::string filePath)
    {
        /* // 1. 创建 staging buffer 用于从 GPU 复制数据到 CPU */
        // std::cout << "GfxTexture::saveToFile width: " << width << std::endl;
        // std::cout << "GfxTexture::saveToFile height: " << height << std::endl;
        VkDeviceSize imageSize = this->_width * this->_height * this->_channels; /* // RGBA 格式 */
        VkBuffer stagingBuffer;
        VkDeviceMemory stagingBufferMemory;
        this->_device->createBuffer1(
            VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &stagingBuffer,
            &stagingBufferMemory,
            imageSize, nullptr);
        /* // 2. 开始命令缓冲区 */
        VkCommandBuffer commandBuffer = this->_beginSingleTimeCommands();

        /* // 3. 将图像布局从 SHADER_READ_ONLY_OPTIMAL 转换到 TRANSFER_SRC_OPTIMAL */
        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        barrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = this->_textureImage;
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = 1;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;
        barrier.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
        barrier.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        this->_device->vkCmdPipelineBarrier(
            commandBuffer,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
            VK_PIPELINE_STAGE_TRANSFER_BIT,
            0,
            0, nullptr,
            0, nullptr,
            1, &barrier);
        /* // 4. 复制图像到 staging buffer */
        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;
        region.imageOffset = {0, 0, 0};
        region.imageExtent = {this->_width, this->_height, 1};
        this->_device->vkCmdCopyImageToBuffer(
            commandBuffer,
            this->_textureImage,
            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            stagingBuffer,
            1,
            &region);
        /* // 5. 将布局转换回 SHADER_READ_ONLY_OPTIMAL */
        barrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        this->_device->vkCmdPipelineBarrier(
            commandBuffer,
            VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
            0,
            0, nullptr,
            0, nullptr,
            1, &barrier);

        this->_endSingleTimeCommands(commandBuffer);
        /* // 6. 映射内存并读取数据 */
        void *data;
        this->_device->vkMapMemory(stagingBufferMemory, 0, imageSize, 0, &data);
        /* // 7. 保存为图片文件 */
        bool success = false;
        std::string extension = filePath.substr(filePath.find_last_of(".") + 1);
        // /* // 使用 stb_image_write 保存 */
        // #define STB_IMAGE_WRITE_IMPLEMENTATION
        // #include <stb_image_write.h>
        if (extension == "png" || extension == "PNG")
        {
            success = stbi_write_png(filePath.c_str(), this->_width, this->_height, this->_channels, data, this->_width * this->_channels);
        }
        else if (extension == "jpg" || extension == "JPG" || extension == "jpeg" || extension == "JPEG")
        {
            success = stbi_write_jpg(filePath.c_str(), this->_width, this->_height, this->_channels, data, 90);
        }
        else if (extension == "bmp" || extension == "BMP")
        {
            success = stbi_write_bmp(filePath.c_str(), this->_width, this->_height, this->_channels, data);
        }
        else
        {
            LOGE("[BooGfx:GfxTexture]::Unsupported image format: %s", extension.c_str());
        }

        /* // 8. 解除内存映射 */
        this->_device->vkUnmapMemory(stagingBufferMemory);
        /* // 9. 清理 staging buffer */
        this->_device->vkDestroyBuffer(stagingBuffer, nullptr);
        this->_device->vkFreeMemory(stagingBufferMemory, nullptr);
        return success;
    }

    void GfxTexture::destroy()
    {
        this->_clearPixels();
        /*  // 销毁采样器 */
        if (this->_textureSampler != VK_NULL_HANDLE)
        {
            this->_device->vkDestroySampler(this->_textureSampler, nullptr);
            this->_textureSampler = VK_NULL_HANDLE;
        }

        /* // 销毁图像视图 */
        if (this->_textureImageView != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyImageView(this->_textureImageView, nullptr);
            this->_textureImageView = VK_NULL_HANDLE;
        }

        /*  // 销毁图像 */
        if (this->_textureImage != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyImage(this->_textureImage, nullptr);
            this->_textureImage = VK_NULL_HANDLE;
        }

        /*  // 释放图像内存 */
        if (this->_textureImageMemory != VK_NULL_HANDLE)
        {
            this->_device->vkFreeMemory(this->_textureImageMemory, nullptr);
            this->_textureImageMemory = VK_NULL_HANDLE;
        }
    }
    GfxTexture::~GfxTexture()
    {
    }
}
