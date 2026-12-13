#include "gfx-renderer-buffer.h"
#include "../base/gfx-buffer.h"
namespace BooGfx
{
    std::map<size_t, GfxBufferPool *> GfxRendererBuffer::_uboPools;
    std::map<size_t, GfxBufferPool *> GfxRendererBuffer::_instancePools;

    GfxBuffer *GfxRendererBuffer::getUBOBuffer(GfxDevice *device, size_t size)
    {
        auto it = _uboPools.find(size);
        if (it == _uboPools.end())
        {
            auto result = _uboPools.emplace(size, new GfxBufferPool());
            it = result.first;
        }
        GfxBufferPool *pool = it->second;

        if (pool->buffers.size() == 0)
        {
            GfxBuffer *buffer = new GfxBuffer(device);
            buffer->create(size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
            buffer->setIsOccupied(true);
            pool->buffers.push_back(buffer);
            return buffer;
        }
        else
        {
            for (auto &buffer : pool->buffers)
            {
                if (!buffer->getIsOccupied())
                {
                    buffer->setIsOccupied(true);
                    return buffer;
                }
            }
            GfxBuffer *buffer = new GfxBuffer(device);
            buffer->create(size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT);
            buffer->setIsOccupied(true);
            pool->buffers.push_back(buffer);
            return buffer;
        }

        return nullptr;
    }
    GfxBuffer *GfxRendererBuffer::getInstanceBuffer(GfxDevice *device, size_t size)
    {
        // if (_instancePools.find(size) == _instancePools.end())
        // {
        //     _instancePools[size] = new GfxBufferPool();
        // }
        // GfxBufferPool *pool = _instancePools[size];
        auto it = _instancePools.find(size);
        if (it == _instancePools.end())
        {
            auto result = _instancePools.emplace(size, new GfxBufferPool());
            it = result.first;
        }
        GfxBufferPool *pool = it->second;

        if (pool->buffers.size() == 0)
        {
            GfxBuffer *buffer = new GfxBuffer(device);
            buffer->create(size, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
            buffer->setIsOccupied(true);
            pool->buffers.push_back(buffer);
            return buffer;
        }
        else
        {
            for (auto &buffer : pool->buffers)
            {
                if (!buffer->getIsOccupied())
                {
                    buffer->setIsOccupied(true);
                    return buffer;
                }
            }
            GfxBuffer *buffer = new GfxBuffer(device);
            buffer->create(size, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
            buffer->setIsOccupied(true);
            pool->buffers.push_back(buffer);
            return buffer;
        }

        return nullptr;
    }
    void GfxRendererBuffer::clearUBOBuffers()
    {
        for (auto &pool : _uboPools)
        {
            for (auto &buffer : pool.second->buffers)
            {
                buffer->setIsOccupied(false);
            }
        }
    }
    void GfxRendererBuffer::clearInstanceBuffers()
    {
        for (auto &pool : _instancePools)
        {
            for (auto &buffer : pool.second->buffers)
            {
                buffer->setIsOccupied(false);
            }
        }
    }

}
