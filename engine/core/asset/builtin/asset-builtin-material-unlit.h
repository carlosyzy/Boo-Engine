
#pragma once

#include <string>
#include <cstddef>

namespace Boo::AssetBuiltinMaterial
{
    const std::string MaterialUnlitConstant = R"({
        "layer": 1,
        "type": 0,
        "vert": "builtin::unlit.vert",
        "frag": "builtin::unlit.frag",
        "polygonMode": 0,
        "cullMode": 0,
        "depthTest": 1,
        "depthWrite": 1,
        "depthCompareOp": 1,
        "stencilTest": 0,
        "stencilFrontCompareOp": 5,
        "stencilFrontFailOp": 0,
        "stencilFrontDepthFailOp": 0,
        "stencilFrontPassOp": 0,
        "stencilBackCompareOp": 5,
        "stencilBackFailOp": 0,
        "stencilBackDepthFailOp": 0,
        "stencilBackPassOp": 0,
        "colorBlend": 1,
        "srcColorBlendFactor": 4,
        "dstColorBlendFactor": 6,
        "colorBlendOp": 0,
        "srcAlphaBlendFactor": 0,
        "dstAlphaBlendFactor": 6,
        "alphaBlendOp": 0,
        "properties": [ 
        
        ], 
        "textures": [
            {
                "name": "mainTexture",
                "path": ""
            }
        ]
    })";
} // namespace Boo::AssetBuiltinMaterial
