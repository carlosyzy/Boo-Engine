#include "asset-load.h"
#include "boo.h"
#include "log.h"
#include "core/asset/asset-manager.h"
#include "core/asset/asset.h"
#include "core/asset/asset-cache.h"
#include "core/asset/asset-task.h"
namespace Boo
{

    AssetLoad::AssetLoad(AssetManager *manager) : _TaskNextID(0), _manager(nullptr)
    {
        this->_manager = manager;
        this->_tasks.reserve(500);
        this->_requests.reserve(500);
    }
    Asset *AssetLoad::loadAsset(const std::string &assetPath)
    {
        if (assetPath.empty())
            return nullptr;
        int taskID = this->_TaskNextID++;
        // 创建任务请求
        AssetTaskRequest *request = new AssetTaskRequest();
        request->taskID = taskID;
        request->isComplete = false;
        request->isMultiAsset = false;
        request->completeCount = 0;
        request->totalCount = 1;
        request->progressCallback = nullptr;
        request->completeCallback0 = nullptr;
        request->completeCallback1 = nullptr;
        this->_requests[taskID] = request;

        AssetTask *task = new AssetTask(this->_manager);
        task->open(assetPath, request);
        Asset *asset = task->load();
        delete task;
        if (asset == nullptr)
        {
            return nullptr;
        }
        return asset;
    }
    int AssetLoad::asyncLoadAsset(const std::string &assetPath, std::function<void(Asset *)> completeCallback)
    {
        if (assetPath.empty())
        {
            LOGE("[Boo:AssetLoad]::asyncLoadAsset: asset path is empty");
            if (completeCallback != nullptr)
            {
                completeCallback(nullptr);
            }
            return -1;
        }

        int taskID = this->_TaskNextID++;
        // 创建任务请求
        AssetTaskRequest *request = new AssetTaskRequest();
        request->taskID = taskID;
        request->isComplete = false;
        request->isMultiAsset = false;
        request->completeCount = 0;
        request->totalCount = 1;
        request->progressCallback = nullptr;
        request->completeCallback0 = completeCallback;
        request->completeCallback1 = nullptr;
        this->_requests[taskID] = request;
        AssetTask *task = new AssetTask(this->_manager);
        std::string taskKey = std::to_string(taskID) + "_" + assetPath;
        this->_tasks[taskKey] = task;
        task->open(assetPath, request);
        return taskID;
    }
    int AssetLoad::asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback)
    {
        int taskID = this->_TaskNextID++;
        // 创建任务请求
        AssetTaskRequest *request = new AssetTaskRequest();
        request->taskID = taskID;
        request->isComplete = false;
        request->isMultiAsset = true;
        request->completeCount = 0;
        request->totalCount = paths.size();
        request->assets.reserve(paths.size());
        request->progressCallback = progressCallback;
        request->completeCallback0 = nullptr;
        request->completeCallback1 = completeCallback;
        this->_requests[taskID] = request;
        for (const std::string &path : paths)
        {
            AssetTask *task = new AssetTask(this->_manager);
            std::string taskKey = std::to_string(taskID) + "_" + path;
            this->_tasks[taskKey] = task;   
            task->open(path, request);
        }
        return taskID;
    }
    /**
     * @brief 异步加载资产目录
     * @param assetPath 资产目录路径
     * @param callback 加载完成回调
     * @return int 任务ID
     */
    int AssetLoad::asyncLoadAssetDir(const std::string &assetPath, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback)
    {
//         if (assetPath.empty())
//         {
//             LOGE("[Boo:AssetLoad]::asyncLoadAssetDir: asset path is empty");
//             if (completeCallback != nullptr)
//             {
//                 completeCallback({});
//             }
//             return -1;
//         }
//         std::vector<std::string> assetFiles;
// #if defined(BOO_PLATFORM_WINDOWS)
//         assetFiles = game->getWindows()->getAssetPathFiles(assetPath);
// #elif defined(BOO_PLATFORM_MACOS)
//         assetFiles = game->getMacOS()->getAssetPathFiles(assetPath);
// #elif defined(BOO_PLATFORM_ANDROID)
//         assetFiles = game->getAndroid()->getAssetPathFiles(assetPath);
// #elif defined(BOO_PLATFORM_HARMONYOS)
//         assetFiles = game->getHarmonyOS()->getAssetPathFiles(assetPath);
// #elif defined(BOO_PLATFORM_LINUX)
//         assetFiles = game->getLinux()->getAssetPathFiles(assetPath);
// #endif
//         return this->asyncLoadAssets(assetFiles, progressCallback, completeCallback);
        return 0;
    }

    void AssetLoad::removeAsyncLoadCall(int &taskID)
    {
        if (taskID <= 0)
        {
            return;
        }
        if (this->_requests.find(taskID) == this->_requests.end())
        {
            return;
        }
        AssetTaskRequest *request = this->_requests[taskID];
        request->progressCallback = nullptr;
        request->completeCallback0 = nullptr;
        request->completeCallback1 = nullptr;
    }
    void AssetLoad::_removeCompleteTask(){
        std::vector<std::string> toRemove;
        std::unordered_map<std::string, AssetTask *> tasks = this->_tasks;
        for (auto &[id, task] : tasks)
        {
            if (task->isComplete())
            {
                toRemove.push_back(id);
            }
        }
        for (const auto &id : toRemove)
        {
            AssetTask *task = this->_tasks[id];
            task->destroy();
            delete task;
            task = nullptr;
            this->_tasks.erase(id);
        }
    }
    void AssetLoad::_removeCompleteRequest(){
        std::vector<int> toRemove;
        std::unordered_map<int, AssetTaskRequest *> requests = this->_requests;
        for (auto &[id, request] : requests)
        {
            if (request->isComplete)
            {
                toRemove.push_back(id);
            }
        }
        for (const auto &id : toRemove)
        {
            AssetTaskRequest *request = this->_requests[id];
            delete request;
            request = nullptr;
            this->_requests.erase(id);
        }
    }

    /**
     * @brief 更新加载任务
     * @param deltaTime 时间间隔
     */
    void AssetLoad::update(float &deltaTime)
    {
        this->_removeCompleteTask();
        this->_removeCompleteRequest();
        int taskCount = 0;
        int maxConcurrency = MAX_LOAD_CONCURRENCY;
        std::unordered_map<std::string, AssetTask *> tasks = this->_tasks;
        for (auto &[taskKey, task] : tasks)
        {
            taskCount++;
            task->load();
            if(taskCount > maxConcurrency){
                break;
            }
        }
    }
    AssetLoad::~AssetLoad()
    {
    }

} // namespace Boo