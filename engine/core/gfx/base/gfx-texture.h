#pragma once
#include <string>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <cstdint>
#include "./gfx-type.h"

namespace BooGfx
{
    class GfxDevice;
    class GfxTexture
    {
    private:
        std::string _uuid;
        GfxDevice *_device;
        uint32_t _width;
        uint32_t _height;
        uint32_t _channels;
        GfxTextureType _textureType;
        VkFormat _format;
        std::vector<uint8_t> _pixels;
        int _changeFlag = 0;

        VkImage _textureImage = VK_NULL_HANDLE;
        VkDeviceMemory _textureImageMemory = VK_NULL_HANDLE;
        VkImageView _textureImageView = VK_NULL_HANDLE;

        // 绑定less 采样器
        // 后续更具不同类型,添加到采样池中,不需要每个纹理都创建一个采样器
        VkSampler _textureSampler = VK_NULL_HANDLE;

        // 绑定less 索引
        uint32_t _bindlessIndex = 0;

        void _updateTextureData();
        void _transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, uint32_t mipLevels = 1);
        VkCommandBuffer _beginSingleTimeCommands();
        void _endSingleTimeCommands(VkCommandBuffer commandBuffer);
        bool _hasStencilComponent(VkFormat format);
        void _copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);
        void _clearPixels();

    public:
        /**
         * @brief 创建纹理
         *
         * @param uuid 纹理uuid
         * @param device 纹理设备
         */
        GfxTexture(std::string uuid, GfxDevice *device);
        void create(uint32_t width, uint32_t height, uint32_t channels, GfxTextureType textureType, VkFormat format);
        /**
         * @brief 创建纹理
         *
         * @param pixels 纹理数据
         * @param width 纹理宽度
         * @param height 纹理高度
         * @param channels 纹理通道数
         * @param format 纹理格式
         */
        void create(uint32_t width, uint32_t height, uint32_t channels, GfxTextureType textureType, VkFormat format, const std::vector<uint8_t> *pixels);
        void createImage(VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkSampleCountFlagBits samples);
        void createImageView(VkImageAspectFlags aspectFlags);
        void crateImageSampler();
        void setPixel(uint32_t x, uint32_t y, std::vector<uint8_t> pixel);
        void updateData();
        bool saveToFile(std::string filePath);
        VkImage getImage();
        VkImageView getImageView();
        VkSampler getSampler();
        std::string getUuid();
        void destroy();

        ~GfxTexture();
    };
}