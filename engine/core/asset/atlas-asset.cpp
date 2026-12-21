#include "log.h"
#include "atlas-asset.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
namespace Boo
{
    AtlasAsset::AtlasAsset(AssetManager *manager) : Asset(manager)
    {
        this->_type = EAssetType::Atlas;
    }
    AtlasAsset::AtlasAsset(AssetManager *manager, std::string path, std::string name) : Asset(manager, path, name)
    {
        this->_type = EAssetType::Atlas;
    }
    AtlasAsset::~AtlasAsset()
    {
    }
    void AtlasAsset::create(std::string &atlasContent)
    {
        json atlasJson = json::parse(atlasContent);
        std::string textureName = atlasJson["image"].get<std::string>();
        json size = atlasJson["size"];
        if (size.is_object())
        {
            this->_atlasWidth = size.contains("w") ? size["w"].get<int>() : 0;
            this->_atlasHeight = size.contains("h") ? size["h"].get<int>() : 0;
        }
        json framesJson = atlasJson["frames"].get<json>();
        this->_parseAtlasFrames(framesJson);
        this->_parseAtlasTexture(textureName);
    }
    void AtlasAsset::_parseAtlasFrames(json &framesJson)
    {
        for (auto &[name, data] : framesJson.items())
        {
            AtlasFrameData atlasFrame{};
            json &frame = data["frame"];
            // 图集中的数据
            if (frame.is_object())
            {
                atlasFrame.x = frame.contains("x") ? frame["x"].get<int>() : 0;
                atlasFrame.y = frame.contains("y") ? frame["y"].get<int>() : 0;
                atlasFrame.w = frame.contains("w") ? frame["w"].get<int>() : 0;
                atlasFrame.h = frame.contains("h") ? frame["h"].get<int>() : 0;
            }
            // // 偏移量
            // json &offset = data["offset"];
            // if (offset.is_object())
            // {
            //     atlasFrame.offsetX = offset.contains("x") ? offset["x"].get<int>() : 0;
            //     atlasFrame.offsetY = offset.contains("y") ? offset["y"].get<int>() : 0;
            // }
            // 是否旋转
            atlasFrame.isRotated = frame.contains("rotated") ? frame["rotated"].get<bool>() : false;
            // 原图尺寸
            json &sourceSize = data["sourceSize"];
            if (sourceSize.is_object())
            {
                atlasFrame.sourceWidth = sourceSize.contains("w") ? sourceSize["w"].get<int>() : 0;
                atlasFrame.sourceHeight = sourceSize.contains("h") ? sourceSize["h"].get<int>() : 0;
            }
            // 非透明布局
            json &sourceColor = data["sourceColor"];
            if (sourceColor.is_object())
            {
                atlasFrame.sourceColorX = sourceColor.contains("x") ? sourceColor["x"].get<int>() : 0;
                atlasFrame.sourceColorY = sourceColor.contains("y") ? sourceColor["y"].get<int>() : 0;
                atlasFrame.sourceColorWidth = sourceColor.contains("w") ? sourceColor["w"].get<int>() : 0;
                atlasFrame.sourceColorHeight = sourceColor.contains("h") ? sourceColor["h"].get<int>() : 0;
            }
            // 原图uv坐标
            atlasFrame.sourceUVX = (atlasFrame.x - atlasFrame.sourceColorX) / static_cast<float>(this->_atlasWidth);
            atlasFrame.sourceUVY = (atlasFrame.y - atlasFrame.sourceColorY) / static_cast<float>(this->_atlasHeight);
            atlasFrame.sourceUVWidth = (atlasFrame.sourceWidth) / static_cast<float>(this->_atlasWidth);
            atlasFrame.sourceUVHeight = (atlasFrame.sourceHeight) / static_cast<float>(this->_atlasHeight);
            // 裁减透明后的uv坐标
            atlasFrame.colorUVX = atlasFrame.x / static_cast<float>(this->_atlasWidth);
            atlasFrame.colorUVY = atlasFrame.y / static_cast<float>(this->_atlasHeight);
            atlasFrame.colorUVWidth = atlasFrame.w / static_cast<float>(this->_atlasWidth);
            atlasFrame.colorUVHeight = atlasFrame.h / static_cast<float>(this->_atlasHeight);
            
            this->_atlasFrames[name] = atlasFrame;
            // std::cout << "AtlasAsset::_parseAtlasFrames: " << name << ":" << atlasFrame.sourceUVX << "," << atlasFrame.sourceUVY << "," << atlasFrame.sourceUVWidth << "," << atlasFrame.sourceUVHeight<< "," << atlasFrame.colorUVX << "," << atlasFrame.colorUVY << "," << atlasFrame.colorUVWidth << "," << atlasFrame.colorUVHeight << std::endl;
        }
    }
    void AtlasAsset::_parseAtlasTexture(std::string &textureName)
    {
        if (textureName.empty())
        {
            return;
        }
        std::filesystem::path parentPath = std::filesystem::path(this->_path).parent_path();
        std::string texturePath = (parentPath / textureName).string();
        Asset *asset = this->_manager->loadAsset(texturePath);
        this->_textureAsset = static_cast<TextureAsset *>(asset);
        if (!this->_textureAsset)
        {
            LOGE("[Boo:AtlasAsset]::Failed to load texture: %s", texturePath.c_str());
        }
    }
    TextureAsset *AtlasAsset::getTextureAsset()
    {
        return this->_textureAsset;
    }
    const AtlasFrameData &AtlasAsset::getAtlasFrame(const std::string &frameName)
    {
        // if (this->_atlasFrames.find(frameName) == this->_atlasFrames.end())
        // {
        //     return this->_atlasFrames[""];
        // }
        auto it=this->_atlasFrames.find(frameName);
        if(it!=this->_atlasFrames.end())
        {
            return it->second;
        }
        return this->_atlasFrames[""];
    }
    void AtlasAsset::destroy()
    {
        if (this->_textureAsset)
        {
            this->_textureAsset->destroy();
        }
        this->_textureAsset = nullptr;
        this->_atlasFrames.clear();
    }
}
