#include "gfx-pipeline.h"
#include "log.h"
#include "gfx-shader.h"
#include "gfx-render-pass.h"
#include "../gfx-device.h"
namespace BooGfx
{
    GfxPipeline::GfxPipeline(GfxDevice *device)
    {
        this->_device = device;
        this->_vkPipelineLayout = VK_NULL_HANDLE;
    }
    void GfxPipeline::create(GfxRenderPass *pass, GfxShader *vertexShader, GfxShader *fragmentShader, VkDescriptorSetLayout descriptorSetLayout, GfxRendererState rendererState)
    {
        this->_isValid = false;
        if (pass == nullptr)
        {
            LOGE("[BooGfx:GfxPipeline]::Create pipeline failed: render pass is null %s", rendererState.generateKey().c_str());
            return;
        }
        if (vertexShader == nullptr)
        {
            LOGE("[BooGfx:GfxPipeline]::Create pipeline failed: vertex shader is null %s", rendererState.generateKey().c_str());
            return;
        }
        if (fragmentShader == nullptr)
        {
            LOGE("[BooGfx:GfxPipeline]::Create pipeline failed: fragment shader is null %s", rendererState.generateKey().c_str());
            return;
        }
        if (descriptorSetLayout == VK_NULL_HANDLE)
        {
            LOGE("[BooGfx:GfxPipeline]::create: descriptorSetLayout  is nullptr");
            return;
        }

        this->_pass = pass;
        this->_vertexShader = vertexShader;
        this->_fragmentShader = fragmentShader;
        this->_descriptorSetLayout = descriptorSetLayout;
        this->_rendererState = rendererState;
        this->_rendererState.pass = pass->getName();
        this->_extent = {};
        this->_extent.width = 100;
        this->_extent.height = 100;
        this->_createPipeline();
    }
    void GfxPipeline::_createPipeline()
    {
        this->_initShaderState();
        this->_initVertexInputState();
        this->_initInputAssemblyState();
        this->_initDynamicState();
        this->_initViewportState();
        this->_initRasterizationState();
        this->_initMultisampleState();
        this->_initDepthStencilState();
        this->_initColorBlendState();
        this->_initPushConstantRange();
        this->_initPipelineLayout();
        this->_initPipeline();
    }

    void GfxPipeline::_initShaderState()
    {
        this->_vertShaderStageInfo = {};
        // 初始化顶点着色器状态
        this->_vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        // VK_SHADER_STAGE_VERTEX_BIT代表是顶点着色器
        this->_vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
        this->_vertShaderStageInfo.module = this->_vertexShader->getShaderModule();
        // 指定想调用什么函数。这意味着可以将多个片段着色器组合到一个着色器模块中，并使用不同的入口点来区分它们的行为。
        this->_vertShaderStageInfo.pName = "main";
        // 初始化片段着色器状态
        this->_fragShaderStageInfo = {};
        this->_fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        // VK_SHADER_STAGE_FRAGMENT_BIT代表是片段着色器
        this->_fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        this->_fragShaderStageInfo.module = this->_fragmentShader->getShaderModule();
        // 指定想调用什么函数。这意味着可以将多个片段着色器组合到一个着色器模块中，并使用不同的入口点来区分它们的行为。
        this->_fragShaderStageInfo.pName = "main";
        // 将顶点着色器和片段着色器添加到着色器阶段列表中
        this->_shaderStages.push_back(this->_vertShaderStageInfo);
        this->_shaderStages.push_back(this->_fragShaderStageInfo);
    }
    /**
     * @brief 初始化顶点输入状态
     * 基础的顶点输入状态，只包含位置和纹理坐标
     */
    void GfxPipeline::_initVertexInputState()
    {
        if (this->_rendererState.layer == GfxRendererLayer::_UI)
        {
            this->_initUIVertexInputState();
        }
        else if (this->_rendererState.layer == GfxRendererLayer::_3D)
        {
            this->_init3DVertexInputState();
        }
    }
    void GfxPipeline::_initUIVertexInputState()
    {
        // 初始化顶点输入属性描述
        this->_vInputBindDescription = {};
        this->_vInputBindDescription.binding = 0;
        this->_vInputBindDescription.stride = sizeof(float) * (3 + 2); // 3个float(顶点坐标) + 2个float(纹理坐标)
        this->_vInputBindDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        // 初始化实例输入属性描述
        this->_vInputBindInstanceDescription = {};
        this->_vInputBindInstanceDescription.binding = 1;
        this->_vInputBindInstanceDescription.stride = sizeof(float) * (16 + 4 + 4 + 4); // 16个float(模型变换矩阵) + 4个float（颜色）+4个float(图集原始rect)+4个float(图集纹理坐标)
        this->_vInputBindInstanceDescription.inputRate = VK_VERTEX_INPUT_RATE_INSTANCE;

        this->_vertexInputAttributes = {
            {
                // 顶点坐标
                .location = 0,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT,
                .offset = 0,
            },
            {
                // 顶点纹理坐标
                .location = 1,
                .binding = 0,
                .format = VK_FORMAT_R32G32_SFLOAT,
                .offset = sizeof(float) * 3,
            },
            //-----实例
            // 矩阵第一行 (location 2)
            {
                .location = 2,
                .binding = 1, // 从绑定1读取！
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = 0,
            },
            // 矩阵第二行 (location 3)
            {
                .location = 3,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 4,
            },
            // 矩阵第三行 (location 4)
            {
                .location = 4,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 8,
            },
            // 矩阵第四行 (location 5)
            {
                .location = 5,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 12,
            },
            // 颜色 (location 6)
            {
                .location = 6,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 16,
            },
            // 图集原始rect (location 7)
            {
                .location = 7,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 20,
            },
            // 图集非透明rect (location 8)
            {
                .location = 8,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 24,
            }};

        this->_vertexInputBindings.push_back(this->_vInputBindDescription);
        this->_vertexInputBindings.push_back(this->_vInputBindInstanceDescription);

        this->_vertexInputInfo = {};
        this->_vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        this->_vertexInputInfo.vertexBindingDescriptionCount = (uint32_t)this->_vertexInputBindings.size();
        this->_vertexInputInfo.pVertexBindingDescriptions = this->_vertexInputBindings.data();
        this->_vertexInputInfo.vertexAttributeDescriptionCount = (uint32_t)this->_vertexInputAttributes.size();
        this->_vertexInputInfo.pVertexAttributeDescriptions = this->_vertexInputAttributes.data();
    }
    void GfxPipeline::_init3DVertexInputState()
    {
        // 初始化顶点输入属性描述
        this->_vInputBindDescription = {};
        this->_vInputBindDescription.binding = 0;
        this->_vInputBindDescription.stride = sizeof(float) * (3 + 3 + 2 + 2 + 2 + 4 + 4); // 3个float(顶点坐标) + 3个float(法线)+ 2个float(纹理坐标0) + 2个float(纹理坐标1) + 2个float(纹理坐标2) + 4个float(颜色) + 4个float(切线) + 16个float(世界矩阵) + 16个float(逆转矩阵)
        this->_vInputBindDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        // 初始化实例输入属性描述
        this->_vInputBindInstanceDescription = {};
        this->_vInputBindInstanceDescription.binding = 1;
        this->_vInputBindInstanceDescription.stride = sizeof(float) * (16 + 16); // 16个float(模型变换矩阵) + 16个float(逆转矩阵)
        this->_vInputBindInstanceDescription.inputRate = VK_VERTEX_INPUT_RATE_INSTANCE;

        this->_vertexInputAttributes = {
            {
                // 顶点坐标
                .location = 0,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT,
                .offset = 0,
            },
            {
                // 法线
                .location = 1,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32_SFLOAT,
                .offset = sizeof(float) * 3,
            },
            {
                // 顶点纹理0坐标
                .location = 2,
                .binding = 0,
                .format = VK_FORMAT_R32G32_SFLOAT,
                .offset = sizeof(float) * (3 + 3),
            },
            {
                // 顶点纹理1坐标
                .location = 3,
                .binding = 0,
                .format = VK_FORMAT_R32G32_SFLOAT,
                .offset = sizeof(float) * (3 + 3 + 2),
            },
            {
                // 顶点纹理2坐标
                .location = 4,
                .binding = 0,
                .format = VK_FORMAT_R32G32_SFLOAT,
                .offset = sizeof(float) * (3 + 3 + 2 + 2),
            },
            {
                // 颜色
                .location = 5,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * (3 + 3 + 2 + 2 + 2),
            },
            {
                // 切线
                .location = 6,
                .binding = 0,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * (3 + 3 + 2 + 2 + 2 + 4),
            },
            //-----实例
            // 矩阵第一行 (location 7)
            {
                .location = 7,
                .binding = 1, // 从绑定1读取！
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 0,
            },
            // 矩阵第二行 (location 8)
            {
                .location = 8,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 4,
            },
            // 矩阵第三行 (location 9)
            {
                .location = 9,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 8,
            },
            // 矩阵第四行 (location 10)
            {
                .location = 10,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 12,
            },
            // 逆矩阵第一行 (location 11)
            {
                .location = 11,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 16,
            },
            // 逆矩阵第二行 (location 12)
            {
                .location = 12,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 20,
            },
            // 逆矩阵第三行 (location 13)
            {
                .location = 13,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 24,
            },
            // 逆矩阵第四行 (location 14)
            {
                .location = 14,
                .binding = 1,
                .format = VK_FORMAT_R32G32B32A32_SFLOAT,
                .offset = sizeof(float) * 28,
            },
        };

        this->_vertexInputBindings.push_back(this->_vInputBindDescription);
        this->_vertexInputBindings.push_back(this->_vInputBindInstanceDescription);

        this->_vertexInputInfo = {};
        this->_vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        this->_vertexInputInfo.vertexBindingDescriptionCount = (uint32_t)this->_vertexInputBindings.size();
        this->_vertexInputInfo.pVertexBindingDescriptions = this->_vertexInputBindings.data();
        this->_vertexInputInfo.vertexAttributeDescriptionCount = (uint32_t)this->_vertexInputAttributes.size();
        this->_vertexInputInfo.pVertexAttributeDescriptions = this->_vertexInputAttributes.data();
    }
    void GfxPipeline::_initInputAssemblyState()
    {
        this->_inputAssemblyInfo = {};
        this->_inputAssemblyInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        this->_inputAssemblyInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        this->_inputAssemblyInfo.primitiveRestartEnable = VK_FALSE;
    }
    void GfxPipeline::_initDynamicState()
    {
        this->_dynamicStateInfo = {};
        this->_dynamicStates = {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR,
            VK_DYNAMIC_STATE_STENCIL_REFERENCE,
            VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
            VK_DYNAMIC_STATE_STENCIL_WRITE_MASK};
        this->_dynamicStateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        this->_dynamicStateInfo.dynamicStateCount = static_cast<uint32_t>(this->_dynamicStates.size());
        this->_dynamicStateInfo.pDynamicStates = this->_dynamicStates.data();
    }
    void GfxPipeline::_initViewportState()
    {
        int width = 10;
        int height = 10;
        this->_viewport = {};
        this->_viewport.x = 0.0f;
        this->_viewport.y = 0.0f;
        this->_viewport.width = (float)(this->_extent.width);
        this->_viewport.height = (float)(this->_extent.height);
        this->_viewport.minDepth = 0.0f;
        this->_viewport.maxDepth = 1.0f;

        // 裁剪定义哪一块区域的像素实际被存储在帧缓存中。任何位于裁剪范围之外都会被光栅化丢弃
        this->_scissor = {};
        this->_scissor.offset = {0, 0};
        this->_scissor.extent = this->_extent;

        this->_viewportInfo = {};
        this->_viewportInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        this->_viewportInfo.viewportCount = 1;
        this->_viewportInfo.pViewports = &this->_viewport;
        this->_viewportInfo.scissorCount = 1;
        this->_viewportInfo.pScissors = &this->_scissor;
    }
    void GfxPipeline::_initRasterizationState()
    {
        this->_rasterizationInfo = {};
        this->_rasterizationInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        this->_rasterizationInfo.depthClampEnable = VK_FALSE;
        this->_rasterizationInfo.rasterizerDiscardEnable = VK_FALSE;
        this->_rasterizationInfo.polygonMode = this->_getPolygonMode(this->_rendererState.polygonMode);
        // this->_rasterizationInfo.polygonMode = VK_POLYGON_MODE_FILL;
        this->_rasterizationInfo.lineWidth = 1.0f;
        this->_rasterizationInfo.cullMode = this->_getCullMode(this->_rendererState.cullMode); // 背面剔除
        // this->_rasterizationInfo.cullMode = VK_CULL_MODE_BACK_BIT; // 背面剔除
        this->_rasterizationInfo.frontFace = VK_FRONT_FACE_CLOCKWISE;
        this->_rasterizationInfo.depthBiasEnable = VK_FALSE; // 禁用深度偏移
    }
    VkPolygonMode GfxPipeline::_getPolygonMode(GfxRendererStatePolygonMode polygonMode)
    {
        if (polygonMode == GfxRendererStatePolygonMode::Fill)
        {
            return VK_POLYGON_MODE_FILL;
        }
        else if (polygonMode == GfxRendererStatePolygonMode::Line)
        {
            return VK_POLYGON_MODE_LINE;
        }
        else
        {
            return VK_POLYGON_MODE_POINT;
        }
    }
    VkCullModeFlags GfxPipeline::_getCullMode(GfxRendererStateCullMode cullMode)
    {
        if (cullMode == GfxRendererStateCullMode::Back)
        {
            return VK_CULL_MODE_BACK_BIT;
        }
        else if (cullMode == GfxRendererStateCullMode::Front)
        {
            return VK_CULL_MODE_FRONT_BIT;
        }
        else
        {
            return VK_CULL_MODE_NONE;
        }
    }

    void GfxPipeline::_initMultisampleState()
    {
        this->_multisampleInfo = {};
        this->_multisampleInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        this->_multisampleInfo.sampleShadingEnable = VK_FALSE;               // MsaaSamples == VK_SAMPLE_COUNT_1_BIT ? VK_FALSE : VK_TRUE;
        this->_multisampleInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT; // MsaaSamples
        this->_multisampleInfo.minSampleShading = 1.0f;
        this->_multisampleInfo.pSampleMask = nullptr;
        this->_multisampleInfo.alphaToCoverageEnable = VK_FALSE;
        this->_multisampleInfo.alphaToOneEnable = VK_FALSE;
    }
    void GfxPipeline::_initDepthStencilState()
    {
        this->_depthStencilInfo = {};
        this->_depthStencilInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;

        // 根据配置启用深度测试
        this->_depthStencilInfo.depthTestEnable = this->_rendererState.depthTest != 0 ? VK_TRUE : VK_FALSE;
        this->_depthStencilInfo.depthWriteEnable = this->_rendererState.depthWrite != 0 ? VK_TRUE : VK_FALSE;
        this->_depthStencilInfo.depthCompareOp = this->_getCompareOp(this->_rendererState.depthCompareOp);

        // 根据配置启用Stencil测试
        this->_depthStencilInfo.stencilTestEnable = this->_rendererState.stencilTest != 0 ? VK_TRUE : VK_FALSE;

        if (this->_rendererState.stencilTest != 0)
        {
            // 配置正面Stencil操作
            this->_depthStencilInfo.front.failOp = this->_getStencilOp(this->_rendererState.stencilFrontFailOp);
            this->_depthStencilInfo.front.depthFailOp = this->_getStencilOp(this->_rendererState.stencilFrontDepthFailOp);
            this->_depthStencilInfo.front.passOp = this->_getStencilOp(this->_rendererState.stencilFrontPassOp);
            this->_depthStencilInfo.front.compareOp = this->_getCompareOp(this->_rendererState.stencilFrontCompareOp);
            this->_depthStencilInfo.front.compareMask = this->_rendererState.stencilFrontCompareMask;
            this->_depthStencilInfo.front.writeMask = this->_rendererState.stencilFrontWriteMask;
            this->_depthStencilInfo.front.reference = this->_rendererState.stencilFrontRreference;

            // 配置背面Stencil操作
            this->_depthStencilInfo.back.failOp = this->_getStencilOp(this->_rendererState.stencilBackFailOp);
            this->_depthStencilInfo.back.depthFailOp = this->_getStencilOp(this->_rendererState.stencilBackDepthFailOp);
            this->_depthStencilInfo.back.passOp = this->_getStencilOp(this->_rendererState.stencilBackPassOp);
            this->_depthStencilInfo.back.compareOp = this->_getCompareOp(this->_rendererState.stencilBackCompareOp);
            this->_depthStencilInfo.back.compareMask = this->_rendererState.stencilBackCompareMask;
            this->_depthStencilInfo.back.writeMask = this->_rendererState.stencilBackWriteMask;
            this->_depthStencilInfo.back.reference = this->_rendererState.stencilBackRreference;
        }
    }
    VkCompareOp GfxPipeline::_getCompareOp(GfxRendererStateCompareOp compareOp)
    {
        if (compareOp == GfxRendererStateCompareOp::Never)
        {
            return VK_COMPARE_OP_NEVER;
        }
        else if (compareOp == GfxRendererStateCompareOp::Less)
        {
            return VK_COMPARE_OP_LESS;
        }
        else if (compareOp == GfxRendererStateCompareOp::LessOrEqual)
        {
            return VK_COMPARE_OP_LESS_OR_EQUAL;
        }
        else if (compareOp == GfxRendererStateCompareOp::Greater)
        {
            return VK_COMPARE_OP_GREATER;
        }
        else if (compareOp == GfxRendererStateCompareOp::GreaterOrEqual)
        {
            return VK_COMPARE_OP_GREATER_OR_EQUAL;
        }
        else if (compareOp == GfxRendererStateCompareOp::Equal)
        {
            return VK_COMPARE_OP_EQUAL;
        }
        else if (compareOp == GfxRendererStateCompareOp::NotEqual)
        {
            return VK_COMPARE_OP_NOT_EQUAL;
        }
        else
        {
            return VK_COMPARE_OP_ALWAYS;
        }
    }
    VkStencilOp GfxPipeline::_getStencilOp(GfxRendererStateStencilOp stencilOp)
    {
        if (stencilOp == GfxRendererStateStencilOp::Keep)
        {
            return VK_STENCIL_OP_KEEP;
        }
        else if (stencilOp == GfxRendererStateStencilOp::Increment_Add)
        {
            return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
        }
        else if (stencilOp == GfxRendererStateStencilOp::Decrement_Subtract)
        {
            return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
        }
        else if (stencilOp == GfxRendererStateStencilOp::Replace)
        {
            return VK_STENCIL_OP_REPLACE;
        }
        return VK_STENCIL_OP_INVERT;
    }
    void GfxPipeline::_initColorBlendState()
    {
        this->_colorBlendAttachment = {};
        this->_colorBlendAttachment.blendEnable = this->_rendererState.colorBlend != 0 ? VK_TRUE : VK_FALSE;
        this->_colorBlendAttachment.srcColorBlendFactor = this->_getBlendFactor(this->_rendererState.srcColorBlendFactor); // VK_BLEND_FACTOR_ONE;
        this->_colorBlendAttachment.dstColorBlendFactor = this->_getBlendFactor(this->_rendererState.dstColorBlendFactor); // VK_BLEND_FACTOR_ZERO;
        this->_colorBlendAttachment.colorBlendOp = this->_getBlendOp(this->_rendererState.colorBlendOp);                   // VK_BLEND_OP_ADD;
        this->_colorBlendAttachment.srcAlphaBlendFactor = this->_getBlendFactor(this->_rendererState.srcAlphaBlendFactor); // VK_BLEND_FACTOR_ONE;
        this->_colorBlendAttachment.dstAlphaBlendFactor = this->_getBlendFactor(this->_rendererState.dstAlphaBlendFactor); // VK_BLEND_FACTOR_ZERO;
        this->_colorBlendAttachment.alphaBlendOp = this->_getBlendOp(this->_rendererState.alphaBlendOp);                   // VK_BLEND_OP_ADD;
        this->_colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

        this->_colorBlendInfo = {};
        this->_colorBlendInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        this->_colorBlendInfo.logicOpEnable = VK_FALSE;
        this->_colorBlendInfo.attachmentCount = 1;
        this->_colorBlendInfo.pAttachments = &this->_colorBlendAttachment;
        this->_colorBlendInfo.logicOp = VK_LOGIC_OP_COPY;
        this->_colorBlendInfo.blendConstants[0] = 0.0f;
        this->_colorBlendInfo.blendConstants[1] = 0.0f;
        this->_colorBlendInfo.blendConstants[2] = 0.0f;
        this->_colorBlendInfo.blendConstants[3] = 0.0f;
    }
    VkBlendFactor GfxPipeline::_getBlendFactor(GfxRendererStateColorBlendFactor blendFactor)
    {
        if (blendFactor == GfxRendererStateColorBlendFactor::Zero)
        {
            return VK_BLEND_FACTOR_ZERO;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::One)
        {
            return VK_BLEND_FACTOR_ONE;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::SrcColor)
        {
            return VK_BLEND_FACTOR_SRC_COLOR;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::DstColor)
        {
            return VK_BLEND_FACTOR_DST_COLOR;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::SrcAlpha)
        {
            return VK_BLEND_FACTOR_SRC_ALPHA;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::DstAlpha)
        {
            return VK_BLEND_FACTOR_DST_ALPHA;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::OneMinusSrcAlpha)
        {
            return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        }
        else if (blendFactor == GfxRendererStateColorBlendFactor::OneMinusDstAlpha)
        {
            return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
        }
        return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    }
    VkBlendOp GfxPipeline::_getBlendOp(GfxRendererStateColorBlendOp blendOp)
    {
        if (blendOp == GfxRendererStateColorBlendOp::Add)
        {
            return VK_BLEND_OP_ADD;
        }
        else if (blendOp == GfxRendererStateColorBlendOp::Subtract)
        {
            return VK_BLEND_OP_SUBTRACT;
        }
        else
        {
            return VK_BLEND_OP_MIN;
        }
    }
    void GfxPipeline::_initPushConstantRange()
    {
        this->_pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        this->_pushConstantRange.offset = 0;
        this->_pushConstantRange.size = sizeof(this->_rendererState.pushConstantSize);
    }
    void GfxPipeline::_initPipelineLayout()
    {
        this->_pipelineLayoutInfo = {};
        this->_pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        // push constant
        this->_pipelineLayoutInfo.pushConstantRangeCount = 0;
        this->_pipelineLayoutInfo.pPushConstantRanges = nullptr;
        // 绑定描述符集布局
        std::vector<VkDescriptorSetLayout> setLayouts;
        setLayouts.push_back(this->_descriptorSetLayout);
        this->_pipelineLayoutInfo.setLayoutCount = setLayouts.size();
        this->_pipelineLayoutInfo.pSetLayouts = setLayouts.data();
        VkResult result = this->_device->vkCreatePipelineLayout(&this->_pipelineLayoutInfo, nullptr, &this->_vkPipelineLayout);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxPipeline]::Failed to create pipeline layout: %s", this->_rendererState.generateKey().c_str());
            return;
        }
    }
    VkPipelineLayout GfxPipeline::getVKPipelineLayout()
    {
        return this->_vkPipelineLayout;
    }

    void GfxPipeline::_initPipeline()
    {
        this->_pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        this->_pipelineInfo.stageCount = this->_shaderStages.size();
        this->_pipelineInfo.pStages = this->_shaderStages.data();
        this->_pipelineInfo.pVertexInputState = &this->_vertexInputInfo;
        this->_pipelineInfo.pInputAssemblyState = &this->_inputAssemblyInfo;
        this->_pipelineInfo.pViewportState = &this->_viewportInfo;
        this->_pipelineInfo.pDynamicState = &this->_dynamicStateInfo; // 关键：设置动态状态
        this->_pipelineInfo.pRasterizationState = &this->_rasterizationInfo;
        this->_pipelineInfo.pMultisampleState = &this->_multisampleInfo;
        this->_pipelineInfo.pColorBlendState = &this->_colorBlendInfo;
        this->_pipelineInfo.pDepthStencilState = &this->_depthStencilInfo;
        this->_pipelineInfo.layout = this->_vkPipelineLayout;
        this->_pipelineInfo.renderPass = this->_pass->getVKRenderPass();
        this->_pipelineInfo.subpass = 0;
        this->_pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
        VkResult result = this->_device->vkCreateGraphicsPipelines(VK_NULL_HANDLE, 1, &this->_pipelineInfo, nullptr, &this->_vkPipeline);
        if (result != VK_SUCCESS)
        {
            LOGE("[BooGfx:GfxPipeline]::Failed to create graphics pipeline: %s", this->_rendererState.generateKey().c_str());
            return;
        }
        this->_isValid = true;
        LOGI("[BooGfx:GfxPipeline]::Graphics pipeline created successfully: %s", this->_rendererState.generateKey().c_str());
    }
    bool GfxPipeline::getIsValid()
    {
        return this->_isValid;
    }
    VkPipeline GfxPipeline::getVKPipeline()
    {
        return this->_vkPipeline;
    }
    void GfxPipeline::destroy()
    {
        // 销毁管线布局（Pipeline Layout）
        if (this->_vkPipelineLayout != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyPipelineLayout(this->_vkPipelineLayout, nullptr);
        }
        this->_vkPipelineLayout = VK_NULL_HANDLE;
        // 销毁图形管线（Pipeline）
        if (this->_vkPipeline != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyPipeline(this->_vkPipeline, nullptr);
        }
        this->_vkPipeline = VK_NULL_HANDLE;
    }
    GfxPipeline::~GfxPipeline()
    {
    }
}