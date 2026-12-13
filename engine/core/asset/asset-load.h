#pragma once
#include <string>
#include <vector>
#include <functional>
#include <filesystem>
#include <unordered_map>
#include <iostream>
namespace Boo
{
    class Asset;
    class AssetManager;
    class AssetTask;
    struct AssetTaskRequest;
    class AssetLoad
    {
    private:
        AssetManager *_manager = nullptr;
        /**
         * @brief 最大加载并发数
         */
        static constexpr int MAX_LOAD_CONCURRENCY = 15;
        int _TaskNextID = 0;
        std::unordered_map<int, AssetTaskRequest*> _requests;
        std::unordered_map<std::string, AssetTask *> _tasks;

        void _removeCompleteTask();
        void _removeCompleteRequest();
    public:
        AssetLoad(AssetManager *manager);
        /**
         * @brief 加载资产
         * @param path 资产路径
         * @return Asset* 资产指针
         */
        Asset *loadAsset(const std::string &path);
        /**
         * @brief 异步加载资产
         * @param path 资产路径
         * @param callback 加载完成回调
         * @return int 任务ID
         */
        int asyncLoadAsset(const std::string &path, std::function<void(Asset *)> callback = nullptr);
        /**
         * @brief 异步加载资产
         * @param path 资产路径
         * @param callback 加载完成回调
         * @return int 任务ID
         */
        int asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback);
        /**
         * @brief 异步加载资产目录
         * @param path 资产目录路径
         * @param progressCallback 加载进度回调
         * @param completeCallback 加载完成回调
         * @return int 任务ID
         */
        int asyncLoadAssetDir(const std::string &path, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback);

        /**
         * @brief 移除异步加载任务回调
         * @param taskID 异步加载任务id
         */
        void removeAsyncLoadCall(int &taskID);
        /**
         * @brief 更新加载任务
         * @param deltaTime 时间间隔
         */
        void update(float &deltaTime);

        ~AssetLoad();
    };

} // namespace Boo
