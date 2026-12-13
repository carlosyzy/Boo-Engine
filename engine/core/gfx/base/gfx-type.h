#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <string>
#include <sstream>
#include <vulkan/vulkan_core.h>

#include "core/builtin/platform.h"
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS)
#include <GLFW/glfw3.h>
#elif defined(BOO_PLATFORM_ANDROID)
#include <vulkan/vulkan_android.h>
#elif defined(BOO_PLATFORM_HARMONYOS)
#include <native_window/external_window.h>
#include <vulkan/vulkan_ohos.h>
#elif defined(BOO_PLATFORM_LINUX)
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_wayland.h>
#endif
namespace BooGfx
{
    /**
     * @brief 渲染器分类
     */
    enum class GfxRendererLayer
    {
        _UI = 0,
        _3D = 1,
    };
    /**
     * @brief 渲染器类型
     */
    enum class GfxRendererType
    {
        _Opaque = 0,
        _Transparent = 1,
    };
    /**
     * @brief 网格模式
     */
    enum class GfxMeshMode
    {
        _UI = 0,
        _3D = 1,
    };
    /**
     * @brief 网格类型
     */
    enum class GfxMeshType
    {
        _STATIC = 0,
        _DYNAMIC = 1,
    };
    /**
     * @brief 着色器类型
     */
    enum class GfxShaderType
    {
        /**
         * 顶点着色器
         */
        _VERTEX = 0,
        /**
         * 片段着色器
         */
        _FRAGMENT = 1,
    };

    enum class GfxTextureFormat
    {
        R8G8B8A8_UNORM = 0,
        R8G8B8A8_SRGB = 1,
        R8_UNORM = 2,
    };
    enum class GfxTextureType
    {
        _STATIC = 0,
        _DYNAMIC = 1,
    };
    /**
     * 多边形模式
     * Fill 填充多边形
     * Line 线框多边形
     */
    enum class GfxRendererStatePolygonMode
    {
        /**
         * 填充多边形
         */
        Fill = 0,
        /**
         * 线框多边形
         */
        Line = 1,

    };
    /**
     * 剔除模式
     * None 不剔除任何三角形
     * Front 剔除正面三角形（逆时针）
     * Back 剔除反面三角形（顺时针）
     */
    enum class GfxRendererStateCullMode
    {
        /**
         * 不剔除任何三角形
         */
        None = 0,
        /**
         * 剔除正面三角形（逆时针）
         */
        Front = 1,
        /**
         * 剔除反面三角形（顺时针）
         */
        Back = 2,
    };

    /**
     * 深度比较操作
     * Never 从不通过深度测试
     * Less 仅当新像素的深度值小于当前深度值时通过
     * LessOrEqual 仅当新像素的深度值小于等于当前深度值时通过
     * Greater 仅当新像素的深度值大于当前深度值时通过
     * GreaterOrEqual 仅当新像素的深度值大于等于当前深度值时通过
     * Equal 仅当新像素的深度值等于当前深度值时通过
     * NotEqual 仅当新像素的深度值不等于当前深度值时通过
     * Always 总是通过深度测试
     */
    enum class GfxRendererStateCompareOp
    {
        /**
         * 从不通过深度测试
         */
        Never = 0,
        /**
         * 仅当新像素的深度值小于当前深度值时通过
         * 特殊效果，如深度相等高亮
         */
        Less = 1,
        /**
         * 仅当新像素的深度值小于等于当前深度值时通过
         * 阴影映射、某些后处理效果
         */
        LessOrEqual = 2,
        /**
         * 仅当新像素的深度值大于当前深度值时通过
         * 反转深度测试、特殊效果
         */
        Greater = 3,
        /**
         * 仅当新像素的深度值大于等于当前深度值时通过
         * 通过  反射、门户效果
         */
        GreaterOrEqual = 4,
        /**
         * 仅当新像素的深度值等于当前深度值时通过
         * 特殊效果，如深度相等高亮
         */
        Equal = 5,
        /**
         * 仅当新像素的深度值不等于当前深度值时通过
         * 轮廓效果、剔除特定深度
         */
        NotEqual = 6,
        /**
         * 总是通过深度测试
         */
        Always = 7,
    };
    /**
     * 模板操作
     * Keep 保持原值
     * Increment_Add 测试通过：值+1
     * Decrement_Subtract 测试通过：值-1
     * Replace 测试通过：替换为参考值
     */
    enum class GfxRendererStateStencilOp
    {
        /**
         * 保持原值
         */
        Keep = 0,
        /**
         * 测试通过：值+1
         */
        Increment_Add = 3,
        /**
         * 测试通过：值-1
         */
        Decrement_Subtract = 4,
        /**
         * 测试通过：替换为参考值
         */
        Replace = 5,

    };
    /**
     * 颜色缓和因子
     * One 加法混合
     * Zero 减法混合
     * SrcColor 源颜色
     * DstColor 目标颜色
     * SrcAlpha 源alpha
     * DstAlpha 目标alpha
     * OneMinusSrcAlpha 源1-minus alpha
     * OneMinusDstAlpha 目标1-minus alpha
     */
    enum class GfxRendererStateColorBlendFactor
    {
        /**
         * 加法混合
         */
        One = 0,
        /**
         * 减法混合
         */
        Zero = 1,
        /**
         * 源颜色
         */
        SrcColor = 2,
        /**
         * 目标颜色
         */
        DstColor = 3,
        /**
         * 源alpha
         */
        SrcAlpha = 4,
        /**
         * 目标alpha
         */
        DstAlpha = 5,
        /**
         * 源1-minus alpha
         */
        OneMinusSrcAlpha = 6,
        /**
         * 目标1-minus alpha
         */
        OneMinusDstAlpha = 7,
    };
    /**
     * 混合模式
     * Add 加法混合
     * Subtract 减法混合
     */
    enum class GfxRendererStateColorBlendOp
    {
        /**
         * 加法混合
         */
        Add = 0,
        /**
         * 减法混合
         */
        Subtract = 1,
    };

    /**
     * @brief 渲染状态
     * 用于存储渲染相关的状态，如渲染类型、着色器、多边形模式、剔除模式、深度测试、深度写入、深度比较操作、模板测试、模板操作、颜色缓和、混合模式、源因子、目标因子等
     */
    struct GfxRendererState
    {
        std::string pass = "";
        /**
         * 渲染器分类
         * 用于确定渲染器的渲染目标，如UI渲染器、3D渲染器等
         */
        GfxRendererLayer layer = GfxRendererLayer::_UI;
        /**
         * 渲染器类型
         * 用于确定渲染器的渲染模式，如透明渲染、不透明渲染等
         */
        GfxRendererType type = GfxRendererType::_Opaque;
        std::string vert = "";
        std::string geom = "";
        std::string frag = "";

        /**
         * 多边形模式
         */
        GfxRendererStatePolygonMode polygonMode = GfxRendererStatePolygonMode::Fill;
        /**
         * 剔除模式
         */
        GfxRendererStateCullMode cullMode = GfxRendererStateCullMode::None;

        /**
         * 深度测试
         * 开关
         */
        int depthTest = 0;
        /**
         * 深度写入
         * 开关
         */
        int depthWrite = 0;
        /**
         * 深度比较操作
         */
        GfxRendererStateCompareOp depthCompareOp = GfxRendererStateCompareOp::Always;

        /**
         * 模板测试
         * 开关
         */
        int stencilTest = 1;
        /**
         * 正面三角形（逆时针）的Stencil操作
         */
        GfxRendererStateCompareOp stencilFrontCompareOp = GfxRendererStateCompareOp::Equal;
        GfxRendererStateStencilOp stencilFrontFailOp = GfxRendererStateStencilOp::Keep;
        GfxRendererStateStencilOp stencilFrontDepthFailOp = GfxRendererStateStencilOp::Keep;
        GfxRendererStateStencilOp stencilFrontPassOp = GfxRendererStateStencilOp::Keep;
        uint32_t stencilFrontCompareMask = 0xFFFFFFFF;
        uint32_t stencilFrontWriteMask = 0xFFFFFFFF;
        uint32_t stencilFrontRreference = 0;
        /**
         * 反面三角形（顺时针）的Stencil操作
         */
        GfxRendererStateCompareOp stencilBackCompareOp = GfxRendererStateCompareOp::Equal;
        GfxRendererStateStencilOp stencilBackFailOp = GfxRendererStateStencilOp::Keep;
        GfxRendererStateStencilOp stencilBackDepthFailOp = GfxRendererStateStencilOp::Keep;
        GfxRendererStateStencilOp stencilBackPassOp = GfxRendererStateStencilOp::Keep;
        uint32_t stencilBackCompareMask = 0xFFFFFFFF;
        uint32_t stencilBackWriteMask = 0xFFFFFFFF;
        uint32_t stencilBackRreference = 0;

        /**
         * 颜色混合
         * 开关
         */
        int colorBlend = 1;
        /**
         * 混合模式
         */
        /**
         * 源颜色混合因子
         */
        GfxRendererStateColorBlendFactor srcColorBlendFactor = GfxRendererStateColorBlendFactor::SrcAlpha;
        /**
         * 目标颜色混合因子
         */
        GfxRendererStateColorBlendFactor dstColorBlendFactor = GfxRendererStateColorBlendFactor::OneMinusSrcAlpha;
        /**
         * 颜色混合操作
         */
        GfxRendererStateColorBlendOp colorBlendOp = GfxRendererStateColorBlendOp::Add;
        /**
         * 源alpha混合因子
         */
        GfxRendererStateColorBlendFactor srcAlphaBlendFactor = GfxRendererStateColorBlendFactor::One;
        /**
         * 目标alpha混合因子
         */
        GfxRendererStateColorBlendFactor dstAlphaBlendFactor = GfxRendererStateColorBlendFactor::OneMinusSrcAlpha;
        /**
         * alpha混合操作
         */
        GfxRendererStateColorBlendOp alphaBlendOp = GfxRendererStateColorBlendOp::Add;
        /**
         * 推送常量大小
         */
        VkDeviceSize pushConstantSize = 0;
        /**
         * 推送常量键
         */
        std::string pushConstantKey = "";

        std::string generateKey() const
        {
            std::stringstream ss;
            ss << std::hex;

            // 使用简短前缀 + 下划线 + 值
            ss << "P:" << pass
               << ",L:" << int(layer)    
               << ",V:" << vert                                             // Vertex Shader
               << ",F:" << frag                                             // Fragment Shader
               << ",PM:" << static_cast<uint32_t>(polygonMode)              // Polygon Mode
               << ",CM:" << static_cast<uint32_t>(cullMode)                 // Cull Mode
               << ",DT:" << depthTest                                       // Depth Test
               << ",DW:" << depthWrite                                      // Depth Write
               << ",DC:" << static_cast<uint32_t>(depthCompareOp)           // Depth Compare
               << ",ST:" << stencilTest                                     // Stencil Test
               << ",SFC:" << static_cast<uint32_t>(stencilFrontCompareOp)   // Stencil Front Compare
               << ",SFF:" << static_cast<uint32_t>(stencilFrontFailOp)      // Stencil Front Fail
               << ",SFD:" << static_cast<uint32_t>(stencilFrontDepthFailOp) // Stencil Front Depth Fail
               << ",SFP:" << static_cast<uint32_t>(stencilFrontPassOp)      // Stencil Front Pass
               << ",SFCM:" << stencilFrontCompareMask                       // Stencil Front Compare Mask
               << ",SFWM:" << stencilFrontWriteMask                         // Stencil Front Write Mask
               << ",SFR:" << stencilFrontRreference                         // Stencil Front Reference
               << ",SBC:" << static_cast<uint32_t>(stencilBackCompareOp)    // Stencil Back Compare
               << ",SBF:" << static_cast<uint32_t>(stencilBackFailOp)       // Stencil Back Fail
               << ",SBD:" << static_cast<uint32_t>(stencilBackDepthFailOp)  // Stencil Back Depth Fail
               << ",SBP:" << static_cast<uint32_t>(stencilBackPassOp)       // Stencil Back Pass
               << ",SBCM:" << stencilBackCompareMask                        // Stencil Back Compare Mask
               << ",SBWM:" << stencilBackWriteMask                          // Stencil Back Write Mask
               << ",SBR:" << stencilBackRreference                          // Stencil Back Reference
               << ",CB:" << colorBlend                                      // Color Blend
               << ",SC:" << static_cast<uint32_t>(srcColorBlendFactor)      // Source Color
               << ",DC:" << static_cast<uint32_t>(dstColorBlendFactor)      // Destination Color
               << ",CBO:" << static_cast<uint32_t>(colorBlendOp)            // Color Blend Op
               << ",SA:" << static_cast<uint32_t>(srcAlphaBlendFactor)      // Source Alpha
               << ",DA:" << static_cast<uint32_t>(dstAlphaBlendFactor)      // Destination Alpha
               << ",ABO:" << static_cast<uint32_t>(alphaBlendOp)            // Alpha Blend Op
               << ",PCS:" << pushConstantSize                               // Push Constant Size
               << ",PCK:" << pushConstantKey;                               // Push Constant Key
            return ss.str();
        }
    };
}