#include "asset-cache.h"
#include "core/asset/asset.h"
#include "core/asset/asset-manager.h"

namespace Boo
{

    AssetCache::AssetCache(AssetManager *manager)
    : _manager(nullptr)
    {
        this->_manager = manager;
    }
    /**
     * @brief 添加资产到缓存
     * @param uuid 资产uuid
     * @param asset 资产指针
     */
    void AssetCache::addAsset(const std::string &path, Asset *asset)
    {
        this->_assets[path] = asset;
    }
    /**
     * @brief 获取资产
     * @param path 资产路径
     * @return Asset* 资产指针
     */
    Asset *AssetCache::getAsset(const std::string &path)
    {
        auto it = this->_assets.find(path);
        if (it != this->_assets.end())
        {
            return it->second;
        }
        return nullptr;
    }
    AssetCache::~AssetCache()
    {
    }

} // namespace Boo