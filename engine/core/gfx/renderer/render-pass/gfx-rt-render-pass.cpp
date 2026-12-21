#include "gfx-rt-render-pass.h"
#include "log.h"
#include "../../gfx-device.h"
namespace BooGfx
{
    GfxRTRenderPass::GfxRTRenderPass(const std::string &name, GfxDevice *device) : GfxRenderPass(name, device)
    {
    }
    void GfxRTRenderPass::create()
    {
        GfxRenderPass::create();
        this->_colorAttachmentFormat = this->_device->getSwapChainImageFormat();
        LOGI("[BooGfx:GfxRTRenderPass]::Creating render pass:%d", this->_colorAttachmentFormat);
        std::vector<VkAttachmentDescription> attachments;
        attachments.resize(2);
        // 1. 颜色附件
        attachments[0].format = this->_colorAttachmentFormat;
        attachments[0].samples = VK_SAMPLE_COUNT_1_BIT;
        attachments[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachments[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachments[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachments[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachments[0].finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        // 2. 深度模板附件
        attachments[1].format = VK_FORMAT_D32_SFLOAT_S8_UINT;  // 32位深度 + 8位模板
        attachments[1].samples = VK_SAMPLE_COUNT_1_BIT;
        attachments[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachments[1].storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;    // 清除模板缓冲
        attachments[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;  // 保存模板缓冲（遮罩需要）
        attachments[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachments[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkAttachmentReference depthAttachmentRef{};
        depthAttachmentRef.attachment = 1;
        depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;
        subpass.pDepthStencilAttachment = &depthAttachmentRef;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.srcAccessMask = 0;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
        renderPassInfo.pAttachments = attachments.data();
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies = &dependency;
        if (this->_device->vkCreateRenderPass(&renderPassInfo, nullptr, &this->_vkRenderPass) != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxRTRenderPass]::Failed to create render pass");
            return;
        }
        LOGI("[BooGfx:GfxRTRenderPass]::Render pass created successfully");
    }
    VkFormat GfxRTRenderPass::getColorAttachmentFormat()
    {
        return this->_colorAttachmentFormat;
    }
    void GfxRTRenderPass::clean()
    {
        GfxRenderPass::clean();
    }
    GfxRTRenderPass::~GfxRTRenderPass()
    {
    }
} // namespace BooGfx















// /**
//  * 渲染pass
//  * 只有一个颜色附件
//  * 保留上一帧的内容
//  */
// GfxBuiltinRenderPass::GfxBuiltinRenderPass(std::string name) : GfxRenderPass(name)
// {
//     this->_name = name;
//     this->_create();
// }
// void GfxBuiltinRenderPass::_create()
// {
//     std::vector<VkAttachmentDescription> attachments;
//     attachments.resize(2);
//     // 1. 颜色附件
//     attachments[0].format = Gfx::_context->getSwapChainImageFormat();
//     attachments[0].samples = VK_SAMPLE_COUNT_1_BIT;
//     attachments[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
//     attachments[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
//     attachments[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
//     attachments[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
//     attachments[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
//     attachments[0].finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
//     // 2. 深度模板附件
//     attachments[1].format = VK_FORMAT_D32_SFLOAT_S8_UINT;  // 32位深度 + 8位模板
//     attachments[1].samples = VK_SAMPLE_COUNT_1_BIT;
//     attachments[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
//     attachments[1].storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
//     attachments[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;    // 清除模板缓冲
//     attachments[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;  // 保存模板缓冲（遮罩需要）
//     attachments[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
//     attachments[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

//     VkAttachmentReference colorAttachmentRef{};
//     colorAttachmentRef.attachment = 0;
//     colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

//     VkAttachmentReference depthAttachmentRef{};
//     depthAttachmentRef.attachment = 1;
//     depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

//     VkSubpassDescription subpass{};
//     subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
//     subpass.colorAttachmentCount = 1;
//     subpass.pColorAttachments = &colorAttachmentRef;
//     subpass.pDepthStencilAttachment = &depthAttachmentRef;

//     VkSubpassDependency dependency{};
//     dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
//     dependency.dstSubpass = 0;
//     dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
//     dependency.srcAccessMask = 0;
//     dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
//     dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
//     dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

//     VkRenderPassCreateInfo renderPassInfo{};
//     renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
//     renderPassInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
//     renderPassInfo.pAttachments = attachments.data();
//     renderPassInfo.subpassCount = 1;
//     renderPassInfo.pSubpasses = &subpass;
//     renderPassInfo.dependencyCount = 1;
//     renderPassInfo.pDependencies = &dependency;
//     if (vkCreateRenderPass(Gfx::_context->getVkDevice(), &renderPassInfo, nullptr, &this->_vkRenderPass) != VK_SUCCESS)
//     {
//         LOGI("[Gfx : RenderPassBuiltin] :: create render pass failed %s", this->_name.c_str());
//         return;
//     }
//     LOGI("[Gfx : RenderPassBuiltin] :: create render pass success %s", this->_name.c_str());
// }

// GfxBuiltinRenderPass::~GfxBuiltinRenderPass()
// {
// }
