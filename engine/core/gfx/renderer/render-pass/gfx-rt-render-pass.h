#pragma once
#include "../../base/gfx-render-pass.h"
/**
 * @brief RT离屏渲染pass
 */
namespace BooGfx
{
    class GfxRTRenderPass : public GfxRenderPass
    {
    public:
        GfxRTRenderPass(const std::string &name, GfxDevice *device);
        void create() override;
        void clean() override;
        VkFormat getColorAttachmentFormat();
        ~GfxRTRenderPass() override;
    };
} // namespace BooGfx
