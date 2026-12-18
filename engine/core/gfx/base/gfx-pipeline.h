
#pragma once
#include <string>
#include <vector>
#include "./gfx-type.h"
namespace BooGfx
{
    class GfxRenderPass;
    class GfxShader;
    class GfxDescriptor;
    class GfxDevice;
    class GfxPipeline
    {
    protected:
        GfxDevice *_device;
        bool _isValid=false;
        /**
         * @brief 渲染通道
         */
        GfxRenderPass *_pass;
        /**
         * @brief 顶点着色器
         */
        GfxShader *_vertexShader;
        /**
         * @brief 描述集布局
         */
        VkDescriptorSetLayout _descriptorSetLayout;
        /**
         * @brief 片段着色器
         */
        GfxShader *_fragmentShader;

        //  管道状态描述
        GfxRendererState _rendererState;
        /**
         * @brief 渲染区域
         */
        VkExtent2D _extent;

        virtual void _createPipeline();

        VkPipelineShaderStageCreateInfo _vertShaderStageInfo;
        VkPipelineShaderStageCreateInfo _fragShaderStageInfo;
        std::vector<VkPipelineShaderStageCreateInfo> _shaderStages;
        /**
         * @brief 初始化着色器状态
         */
        virtual void _initShaderState();
        VkVertexInputBindingDescription _vInputBindDescription;
        std::vector<VkVertexInputAttributeDescription> _vertexInputAttributes;

        //  顶点输入- 逐实例输入绑定描述
        VkVertexInputBindingDescription _vInputBindInstanceDescription;
        std::vector<VkVertexInputAttributeDescription> _vertexInputInstanceAttributes;

        //  顶点输入绑定描述集合
        std::vector<VkVertexInputBindingDescription> _vertexInputBindings;

        //  顶点输入状态描述
        VkPipelineVertexInputStateCreateInfo _vertexInputInfo;
        virtual void _initVertexInputState();
        virtual void _initUIVertexInputState();
        virtual void _init3DVertexInputState();

        //  输入装配状态描述
        VkPipelineInputAssemblyStateCreateInfo _inputAssemblyInfo;
        virtual void _initInputAssemblyState();

        //  视图端口状态描述
        std::vector<VkDynamicState> _dynamicStates;
        VkPipelineDynamicStateCreateInfo _dynamicStateInfo;
        virtual void _initDynamicState();

        VkViewport _viewport;
        VkRect2D _scissor;
        //  视图端口状态描述
        VkPipelineViewportStateCreateInfo _viewportInfo;
        virtual void _initViewportState();

        //  光栅化状态描述
        VkPipelineRasterizationStateCreateInfo _rasterizationInfo;
        VkPolygonMode _getPolygonMode(GfxRendererStatePolygonMode polygonMode);
        VkCullModeFlags _getCullMode(GfxRendererStateCullMode cullMode);
        virtual void _initRasterizationState();

        //  多样本状态描述
        VkPipelineMultisampleStateCreateInfo _multisampleInfo;
        virtual void _initMultisampleState();

        //  深度测试状态描述
        VkPipelineDepthStencilStateCreateInfo _depthStencilInfo;
        VkCompareOp _getCompareOp(GfxRendererStateCompareOp compareOp);
        VkStencilOp _getStencilOp(GfxRendererStateStencilOp stencilOp);
        virtual void _initDepthStencilState();

        //  颜色混合状态描述
        VkPipelineColorBlendAttachmentState _colorBlendAttachment;
        VkPipelineColorBlendStateCreateInfo _colorBlendInfo;
        VkBlendFactor _getBlendFactor(GfxRendererStateColorBlendFactor blendFactor);
        VkBlendOp _getBlendOp(GfxRendererStateColorBlendOp blendOp);
        virtual void _initColorBlendState();

        // PushConstantRange
        VkPushConstantRange _pushConstantRange;
        virtual void _initPushConstantRange();

        /**
         * @brief Vulkan 管道布局
         */
        GfxDescriptor *_descriptor;
        VkPipelineLayoutCreateInfo _pipelineLayoutInfo;
        VkPipelineLayout _vkPipelineLayout;
        virtual void _initPipelineLayout();

        /**
         * @brief Vulkan 管道
         * 包含了渲染管线的所有状态，如顶点输入、绑定点、动态状态、渲染目标、深度测试、模板测试、颜色混合等
         */
        VkGraphicsPipelineCreateInfo _pipelineInfo{};
        VkPipeline _vkPipeline;
        virtual void _initPipeline();

    public:
        GfxPipeline(GfxDevice *device);
        void create(GfxRenderPass *pass, GfxShader *vertexShader, GfxShader *fragmentShader, VkDescriptorSetLayout descriptorSetLayout,GfxRendererState rendererState);
        VkPipeline getVKPipeline();
        VkPipelineLayout getVKPipelineLayout();
        std::vector<VkDescriptorSet> getDescriptorSets();
        GfxDescriptor *getDescriptor();
        bool getIsValid();
        void destroy();
         ~GfxPipeline();
    };
}