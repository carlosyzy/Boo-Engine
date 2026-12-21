#pragma once

#include <string>
#include <cstddef>

namespace Boo::AssetBuiltinMaterial {
    const std::string MaterialUIMaskAddConstant = R"({
        "layer": 0, 
        "type": 0, 
        "vert": "builtin::ui-mask.vert", 
        "frag": "builtin::ui-mask.frag", 
        "polygonMode": 0,
        "cullMode": 0,
        "depthTest": 0,
        "depthWrite": 0,
        "depthCompareOp": 7,
        "stencilTest": 1,
        "stencilFrontCompareOp": 7,
        "stencilFrontFailOp": 0,
        "stencilFrontDepthFailOp": 0,
        "stencilFrontPassOp": 3,
        "stencilBackCompareOp": 7,
        "stencilBackFailOp": 0,
        "stencilBackDepthFailOp": 0,
        "stencilBackPassOp": 3,
        "colorBlend": 1,
        "srcColorBlendFactor": 4,
        "dstColorBlendFactor": 6,
        "colorBlendOp": 0,
        "srcAlphaBlendFactor": 0,
        "dstAlphaBlendFactor": 6,
        "alphaBlendOp": 0,
        "properties": [], 
        "textures": []
    })";
    const std::string MaterialUIMaskSubConstant = R"({
        "layer": 0, 
        "type": 0, 
        "vert": "builtin::ui-mask.vert", 
        "frag": "builtin::ui-mask.frag", 
        "polygonMode": 0,
        "cullMode": 0,
        "depthTest": 0,
        "depthWrite": 0,
        "depthCompareOp": 7,
        "stencilTest": 1,
        "stencilFrontCompareOp": 7,
        "stencilFrontFailOp": 0,
        "stencilFrontDepthFailOp": 0,
        "stencilFrontPassOp": 4,
        "stencilBackCompareOp": 7,
        "stencilBackFailOp": 0,
        "stencilBackDepthFailOp": 0,
        "stencilBackPassOp": 4,
        "colorBlend": 1,
        "srcColorBlendFactor": 4,
        "dstColorBlendFactor": 6,
        "colorBlendOp": 0,
        "srcAlphaBlendFactor": 0,
        "dstAlphaBlendFactor": 6,
        "alphaBlendOp": 0,
        "properties":[],
        "textures":{}
    })";
} // namespace Boo::AssetBuiltinMaterial
