#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include "./gfx-type.h"
namespace BooGfx
{
    class GfxDevice;
    class GfxRenderPass
    {
    private:
    protected:
        GfxDevice *_device = nullptr;
        std::string _name;
        VkFormat _colorAttachmentFormat = VK_FORMAT_UNDEFINED;
        VkRenderPass _vkRenderPass = VK_NULL_HANDLE;
    public:
        GfxRenderPass(const std::string &name, GfxDevice *device);
        VkRenderPass getVKRenderPass();
        const std::string &getName();
        virtual void create();
        virtual void clean();
        virtual ~GfxRenderPass();
    };
} // namespace BooGfx
