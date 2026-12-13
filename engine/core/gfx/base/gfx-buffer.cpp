#include "gfx-buffer.h"
#include "../gfx-device.h"
#include "log.h"

namespace BooGfx
{

    GfxBuffer::GfxBuffer(GfxDevice *device)
    {
        this->_device = device;
        this->_buffer = VK_NULL_HANDLE;
        this->_bufferMemory = VK_NULL_HANDLE;
        this->_bufferMapped = VK_NULL_HANDLE;
    }
    void GfxBuffer::create(size_t size, VkBufferUsageFlags usageFlags)
    {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usageFlags; // VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;  VK_BUFFER_USAGE_VERTEX_BUFFER_BIT
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        VkResult result = this->_device->vkCreateBuffer(&bufferInfo, nullptr, &this->_buffer);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxBuffer]::Failed to create buffer");
            return ;
        }
        // 获取内存需求
        VkMemoryRequirements memRequirements;
        this->_device->vkGetBufferMemoryRequirements(this->_buffer, &memRequirements);
        // 分配内存
        VkMemoryAllocateInfo memAlloc{};
        memAlloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        memAlloc.allocationSize = memRequirements.size;
        memAlloc.memoryTypeIndex = this->_device->getMemoryTypeIndex(memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        result = this->_device->vkAllocateMemory(&memAlloc, nullptr, &this->_bufferMemory);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxBuffer]::Failed to allocate buffer memory");
            return;
        }
        result = this->_device->vkBindBufferMemory(this->_buffer, this->_bufferMemory, 0);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxBuffer]::Failed to bind buffer memory");
            return;
        }
        result = this->_device->vkMapMemory(this->_bufferMemory, 0, size, 0, &this->_bufferMapped);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxBuffer]::Failed to map buffer memory");
            return;
        }
    }
    void GfxBuffer::updateData(void *data, size_t size)
    {
        memcpy(this->_bufferMapped, data,size);
    }
    void GfxBuffer::setIsOccupied(bool isOccupied)
    {
        this->_isOccupied = isOccupied;
    }
    bool GfxBuffer::getIsOccupied() const
    {
        return this->_isOccupied;
    }
    void *GfxBuffer::getMappedData()
    {
        return this->_bufferMapped;
    }
    VkBuffer GfxBuffer::getBuffer() const
    {
        return this->_buffer;
    }
    void GfxBuffer::destroy()
    {
        if (this->_bufferMapped != VK_NULL_HANDLE)
        {
            this->_device->vkUnmapMemory(this->_bufferMemory);
            this->_bufferMapped = VK_NULL_HANDLE;
        }

        if (this->_buffer != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyBuffer(this->_buffer, nullptr);
            this->_buffer = VK_NULL_HANDLE;
        }
        if (this->_bufferMemory != VK_NULL_HANDLE)
        {
            this->_device->vkFreeMemory(this->_bufferMemory, nullptr);
            this->_bufferMemory = VK_NULL_HANDLE;
        }
    }
    GfxBuffer::~GfxBuffer()
    {
    }
}