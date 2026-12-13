#include "gfx-present-render-pass.h"
#include "log.h"
#include "../../gfx-device.h"
namespace BooGfx
{
    GfxPresentRenderPass::GfxPresentRenderPass(const std::string &name, GfxDevice *device) : GfxRenderPass(name, device)
    {
    }
    void GfxPresentRenderPass::create()
    {
        GfxRenderPass::create();
        this->_colorAttachmentFormat = this->_device->getSwapChainImageFormat();
        LOGI("[BooGfx:GfxPresentRenderPass]::Creating render pass:%d", this->_colorAttachmentFormat);
        VkAttachmentDescription colorAttachment = {};
        // 颜色缓冲附着(VkImageView)的格式
        colorAttachment.format = this->_colorAttachmentFormat;
        // 指定采样数，没有使用多重采样，设置为1
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        // 重要！VK_ATTACHMENT_LOAD_OP_CLEAR
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;

        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorAttachmentRef = {};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass = {};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;

        VkSubpassDependency dependency = {};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.srcAccessMask = 0;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

        VkRenderPassCreateInfo renderPassInfo = {};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = 1;
        renderPassInfo.pAttachments = &colorAttachment;
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies = &dependency;
        if (this->_device->vkCreateRenderPass(&renderPassInfo, nullptr, &this->_vkRenderPass) != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxPresentRenderPass]::Failed to create render pass");
            return;
        }
        LOGI("[BooGfx:GfxPresentRenderPass]::Render pass created successfully");
    }
    VkFormat GfxPresentRenderPass::getColorAttachmentFormat()
    {
        return this->_colorAttachmentFormat;
    }
    void GfxPresentRenderPass::clean()
    {
        GfxRenderPass::clean();
    }
    GfxPresentRenderPass::~GfxPresentRenderPass()
    {
    }
} // namespace BooGfx