#pragma once
#include "../../base/gfx-render-pass.h"
/**
 * @brief 上屏渲染pass
 */
namespace BooGfx
{
    class GfxPresentRenderPass : public GfxRenderPass
    {
    public:
        GfxPresentRenderPass(const std::string &name, GfxDevice *device);
        void create() override;
        void clean() override;
        VkFormat getColorAttachmentFormat();
        ~GfxPresentRenderPass() override;
    };
} // namespace BooGfx
