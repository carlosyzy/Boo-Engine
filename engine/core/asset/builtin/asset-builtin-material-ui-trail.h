#pragma once

#include <string>
#include <cstddef>

namespace Boo::AssetBuiltinMaterial {
    const std::string MaterialUITrailConstant = R"({
        "layer": 0, 
        "type": 0, 
        "vert": "builtin::ui-trail.vert", 
        "frag": "builtin::ui-trail.frag", 
        "polygonMode": 0, 
        "cullMode": 0, 
        "depthTest": 0, 
        "depthWrite": 0, 
        "depthCompareOp": 7, 
        "stencilTest": 1, 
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
            },
            {
                "name": "texture1",
                "path": ""
            },
            {
                "name": "texture2",
                "path": ""
            }
        ]
    })";
} // namespace Boo::AssetBuiltinMaterial
