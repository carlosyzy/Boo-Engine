#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <any>
#include <filesystem>
#include <functional>
namespace Boo
{
    class Asset;
    class AssetManager;
    /**
     * @brief 资产缓存类
     */
    class AssetCache
    {
    private:
        AssetManager *_manager = nullptr;
        /**
         * 全局资产映射
         * key: 资产路径 全局唯一
         * value : 资产实例指针
         */
        std::unordered_map<std::string, Asset *> _assets;

    public:
        AssetCache(AssetManager *manager);
        /**
         * @brief 添加资产到缓存
         * @param uuid 资产uuid
         * @param asset 资产实例指针
         */
        void addAsset(const std::string &path, Asset *asset);
        /**
         * @brief 通过资产uuid获取资产实例指针
         * @param uuid 资产uuid
         * @return Asset* 资产实例指针
         */
        Asset *getAsset(const std::string &path);

        ~AssetCache();
    };

} // namespace Boo
