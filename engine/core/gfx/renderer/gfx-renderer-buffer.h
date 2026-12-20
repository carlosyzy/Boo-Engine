#pragma once
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_map>
#include <map>
#include <array>
#include <cstdint>
#include "../base/gfx-type.h"
namespace BooGfx
{
    class GfxBuffer;
    class GfxDevice;
    struct GfxBufferPool
    {
        std::vector<GfxBuffer *> buffers;
    };
    class GfxRendererBuffer
    {
        private:
            static std::map<size_t, GfxBufferPool *> _uboPools;
            static std::map<size_t, GfxBufferPool *> _instancePools;
            static std::map<size_t, GfxBufferPool *> _ssboPools;
        public:
            static GfxBuffer *getUBOBuffer(GfxDevice *device, size_t size);
            static GfxBuffer *getInstanceBuffer(GfxDevice *device, size_t size);
            static GfxBuffer *getSSBOBuffer(GfxDevice *device, size_t size);
            static void clearUBOBuffers();
            static void clearInstanceBuffers();
            static void clearSSBOBuffers();
    };
} // namespace BooGfx
