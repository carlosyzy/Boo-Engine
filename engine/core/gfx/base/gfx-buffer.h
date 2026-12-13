#pragma once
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
    class GfxBuffer
    {
    private:
        GfxDevice *_device;
        // 现有的成员变量...
        VkBuffer _buffer;
        VkDeviceMemory _bufferMemory;
        void *_bufferMapped;
        /**
         * @brief 缓冲区是否被占用
         */
        bool _isOccupied = false;

    public:
        GfxBuffer(GfxDevice *device);
        void create(size_t size, VkBufferUsageFlags usageFlags);
        void updateData(void *data, size_t size);
        void setIsOccupied(bool isOccupied);
        bool getIsOccupied() const;
        void *getMappedData();
        VkBuffer getBuffer() const;
        void destroy();
        ~GfxBuffer();
    };
}

// #include "../gfx-struct.h"
