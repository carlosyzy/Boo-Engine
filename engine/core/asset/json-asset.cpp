#include "json-asset.h"
#include "asset-manager.h"
namespace Boo
{
    JsonAsset::JsonAsset(AssetManager *manager): Asset(manager), _json()
    {
        this->_type = EAssetType::Json;
    }
    JsonAsset::JsonAsset(AssetManager *manager, std::string path, std::string name): Asset(manager, path, name), _json()
    {
        this->_type = EAssetType::Json;
    }

    void JsonAsset::create(const std::string &originalData)
    {
        this->_originalData = originalData;
        this->_json = json::parse(originalData);
    }
    const json& JsonAsset::getJson()
    {
        return this->_json;
    }
    void JsonAsset::destroy()
    {
    }
}