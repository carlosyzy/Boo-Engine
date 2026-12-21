#include "gfx-render-pass.h"
#include "core/gfx/gfx-device.h"
namespace BooGfx
{

    GfxRenderPass::GfxRenderPass(const std::string &name, GfxDevice *device) : _name(name), _device(device)
    {
    }
    void GfxRenderPass::create()
    {
    }
    const std::string &GfxRenderPass::getName()
    {
        return this->_name;
    }
    VkRenderPass GfxRenderPass::getVKRenderPass()
    {
        return this->_vkRenderPass;
    }
    void GfxRenderPass::clean()
    {
        if (this->_vkRenderPass != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyRenderPass(this->_vkRenderPass,nullptr);
        }
        this->_vkRenderPass = VK_NULL_HANDLE;
    }
    GfxRenderPass::~GfxRenderPass()
    {
        if (this->_vkRenderPass != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyRenderPass(this->_vkRenderPass,nullptr);
            this->_vkRenderPass = VK_NULL_HANDLE;
        }
    }
}