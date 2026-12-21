#pragma once
#include "asset.h"
#include <unordered_map>
#include "core/asset/asset.h"
#include "core/util/json-util.h"
namespace Boo
{
    class AssetManager;
    class TextureAsset;
    struct AtlasFrameData
    {
        // 坐标系：左上角为原点，x轴向右，y轴向下 ，单位：像素
        // w：宽度，h：高度
        int x; 
        int y; 
        int w; 
        int h;
        // 旋转角度
        bool isRotated;
        // // 偏移量
        // int offsetX; 
        // int offsetY;
        // 原图尺寸 sourceSize：整张原图多大（含透明边的完整画布）
        int sourceWidth; 
        int sourceHeight;
        //非透明布局 这张原图里，真正有像素的那块在哪个位置、多大
        int sourceColorX; 
        int sourceColorY; 
        int sourceColorWidth; 
        int sourceColorHeight;

        // 原图uv坐标 使用原图尺寸,偏移已经包含在那,如果图片有透明裁减,可能会包含其他图片像素
        float sourceUVX;
        float sourceUVY;
        float sourceUVWidth;
        float sourceUVHeight;
        // 裁减透明后的uv坐标 使用原图尺寸,偏移已经包含在那,如果图片有透明裁减,可能会包含其他图片像素
        float colorUVX;
        float colorUVY;
        float colorUVWidth;
        float colorUVHeight;

    };
    
    class AtlasAsset : public Asset
    {
    private:
        int _atlasWidth;
        int _atlasHeight;
        TextureAsset *_textureAsset;
        std::unordered_map<std::string, AtlasFrameData> _atlasFrames;
        void _parseAtlasFrames(json &atlasContent);
        void _parseAtlasTexture(std::string &textureName);
    public:
        AtlasAsset(AssetManager *manager);
        AtlasAsset(AssetManager *manager, std::string path, std::string name);
        void create(std::string &atlasContent);
        TextureAsset *getTextureAsset();
        const AtlasFrameData &getAtlasFrame(const std::string &frameName);
        void destroy() override;
        ~AtlasAsset();
    };
}
