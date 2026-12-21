#pragma once
#include <cstdint>
namespace BooGfx{
    class GfxRendererContext {
    public:
        // Maximum byte range of one storage-buffer descriptor; initialized by GfxDevice::init.
        static uint32_t maxStorageBufferRange;
        static float time;
        static int StencilRef;  // 类内声明（不是定义）
    };
}