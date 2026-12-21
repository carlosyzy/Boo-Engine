
#pragma once
#include <string>
#include <functional>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>
#include <filesystem>

namespace Boo
{
    enum class EShaderType:int;
    class Asset;
    class ShaderAsset;
    class AssetManager;
    class AssetCache;
    class SceneAsset;
    struct AssetTaskRequest
    {
        /**
         * @brief 任务ID
         */
        int taskID;
        /**
         * @brief 已加载资产数量
         */
        int completeCount = 0;
        /**
         * @brief 总资产数量
         * 用于多资产加载任务
         */ 
        int totalCount = 0;
        /**
         * @brief 是否完成
         */
        bool isComplete = false;
        /**
         * @brief 是否多资产加载任务
         */
        bool isMultiAsset = false;
        /**
         * @brief 加载的资产列表
         */
        std::vector<Asset *> assets;
        /**
         * @brief 加载进度回调
         */
        std::function<void(int, int)> progressCallback = nullptr;   
        /**
         * @brief 加载完成回调
         */
        std::function<void(Asset *)> completeCallback0;
        std::function<void(std::vector<Asset *>)> completeCallback1;
        
    };
    /**
     * @brief 资产加载任务
     */
    class AssetTask
    {
    private:
        AssetManager *_manager = nullptr;
        /**
         * @brief 资产路径
         */
        std::string _assetPath = "";
        /**
         * @brief 资产加载任务请求
         */
        AssetTaskRequest *_request = nullptr;
        /**
         * @brief 发送异步加载回调
         * @param asset 资产
         */
        void _emitAsyncCallback(Asset *asset);

        bool _isComplete = false;
    private:
        bool _isTextureAsset(const std::string &assetPath);
        bool _isGLSLVertexAsset(const std::string &assetPath);
        bool _isGLSLFragAsset(const std::string &assetPath);
        bool _isSPVAsset(const std::string &assetPath);
        bool _isMaterialAsset(const std::string &assetPath);
        bool _isGLBAsset(const std::string &assetPath);
        bool _isBMFontAsset(const std::string &assetPath);
        bool _isAudioAsset(const std::string &assetPath);
        bool _isJsonAsset(const std::string &assetPath);
        bool _isAtlasAsset(const std::string &assetPath);

        /**
         * @brief 创建贴图
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createTexture(const std::string &assetPath);
        /**
         * @brief 创建着色器
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createGLSLShader(const std::string &assetPath, const EShaderType &type);
        Asset *_createSPVShader(const std::string &assetPath);

        /**
         * @brief 创建材质
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createMaterial(const std::string &assetPath);

        /**
         * @brief 创建glb资产
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createGLBAsset(const std::string &assetPath);
        /**
         * @brief 创建bmfont资产
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createBMFontAsset(const std::string &assetPath);
        /**
         * @brief 创建音频资产
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createAudioAsset(const std::string &assetPath);
        /**
         * @brief 创建json资产
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createJsonAsset(const std::string &assetPath);
        /**
         * @brief 创建atlas资产
         *
         * @param resKey 资产键值
         * @param fullPath 资产路径
         */
        Asset *_createAtlasAsset(const std::string &assetPath);

    public:
        AssetTask(AssetManager *manager);
        /**
         * @brief 打开资产加载任务
         * @param request 资产加载任务请求
         */
        void open(const std::string &assetPath, AssetTaskRequest *request);
        /**
         * @brief 加载资产
         * @param rootPath 资产根路径
         * @param assetPath 资产路径:相对于资产根路径
         * @return Asset* 资产实例
         */
        Asset *load();
        /**
         * @brief 是否完成
         * @return bool 是否完成
         */
        bool isComplete();
        /**
         * @brief 销毁资产加载任务
         */
        void destroy();

        ~AssetTask();
    };

} // namespace Boo