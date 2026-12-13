#pragma once
#include <cstdint>
#include <string>
#include <sstream>
#include <iomanip>
#include <random>
#include <chrono>
#include <functional>
#include "./gfx-type.h"

namespace BooGfx
{
    class GfxRenderer;
    class GfxTexture;
    class GfxRenderPass;
    class GfxDevice;
    class GfxRenderTexture
    {
    private:
        std::string _uuid="";
        GfxDevice *_device = nullptr;
        GfxRenderer* _renderer = nullptr;
        uint32_t _width;
        uint32_t _height;
        std::string _colorUuid;
        std::string _depthUuid;
        GfxTexture *_colorTexture = nullptr;
        GfxTexture *_depthTexture = nullptr;

        GfxRenderPass *_pass = nullptr;
        VkFramebuffer _framebuffer = VK_NULL_HANDLE;
        VkCommandBuffer _commandBuffer = VK_NULL_HANDLE;
        bool _cleanFlag = false;

        virtual void _createTextures();
        virtual void _createFrameBuffer();
        virtual void _createCommandBuffer();
        virtual void _initializeRenderTexture();

    public:
        GfxRenderTexture(std::string uuid, GfxDevice *device, GfxRenderer *renderer);
        void create(GfxRenderPass* pass, int width, int height);
        void resize(uint32_t width, uint32_t height);
        void clean();
        void reset();
        void frameRendererBefore();
        const std::string &getUuid() const;
        GfxTexture* getColorTexture();
        VkFramebuffer &getFramebuffer();
        VkCommandBuffer &getCommandBuffer();
        
        const uint32_t &getWidth() const;
        const uint32_t &getHeight() const;
        bool saveToFile(std::string filePath);
        void destroy();
        ~GfxRenderTexture();
    };
}