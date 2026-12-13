#include "asset-manager.h"
#include "log.h"
#include "core/asset/file-loader.h"
#include "core/asset/asset-load.h"
#include "core/asset/asset-cache.h"
#include "core/asset/asset-builtin.h"
#include "core/asset/material-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/json-asset.h"

namespace Boo
{

	AssetManager::AssetManager(FileLoader *loader) : _assetsLoad(nullptr),
													 _assetsCache(nullptr),
													 _assetsBuiltin(nullptr),
													 _loader(loader)

	{
		this->_assetsLoad = new AssetLoad(this);
		this->_assetsCache = new AssetCache(this);
		this->_assetsBuiltin = new AssetBuiltin(this);
		this->_loadSetting();
	}
	void AssetManager::_loadSetting()
	{
		std::string settingStr = "";
		this->_loader->loadText("setting.json", settingStr);
		this->_setting = json::parse(settingStr);
	}
	const json &AssetManager::getSetting()
	{
		return this->_setting;
	}
	FileLoader *AssetManager::getFileLoader()
	{
		return this->_loader;
	}

	AssetLoad *AssetManager::getAssetsLoad()
	{
		return this->_assetsLoad;
	}
	AssetCache *AssetManager::getAssetsCache()
	{
		return this->_assetsCache;
	}
	void AssetManager::setMaxLoadCount(int count)
	{
	}
	Asset *AssetManager::loadAsset(const std::string &path)
	{
		return this->_assetsLoad->loadAsset(path);
	}
	int AssetManager::asyncLoadAsset(const std::string &path, std::function<void(Asset *)> callback)
	{
		return this->_assetsLoad->asyncLoadAsset(path, callback);
	}
	/**
	 * @brief 异步加载资产
	 */
	int AssetManager::asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(std::vector<Asset *>)> completeCallback)
	{
		return this->_assetsLoad->asyncLoadAssets(paths, nullptr, completeCallback);
	}
	int AssetManager::asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback)
	{
		return this->_assetsLoad->asyncLoadAssets(paths, progressCallback, completeCallback);
	}
	/**
	 * @brief 异步加载资产目录
	 */
	int AssetManager::asyncLoadAssetDir(const std::string &path, std::function<void(std::vector<Asset *>)> completeCallback)
	{
		return this->_assetsLoad->asyncLoadAssetDir(path, nullptr, completeCallback);
	}
	int AssetManager::asyncLoadAssetDir(const std::string &path, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback)
	{
		return this->_assetsLoad->asyncLoadAssetDir(path, progressCallback, completeCallback);
	}

	/**
	 * @brief 移除异步加载回调
	 */
	void AssetManager::removeAsyncLoadCall(int taskID)
	{
		this->_assetsLoad->removeAsyncLoadCall(taskID);
	}

	Asset *AssetManager::getAsset(const std::string &path, bool loadIfNotFound)
	{
		if (path.empty())
			return nullptr;
		if (loadIfNotFound)
		{
			return this->_assetsLoad->loadAsset(path);
		}
		return this->_assetsCache->getAsset(path);
	}
	void AssetManager::unloadAsset(const std::string &path)
	{
		// LOGI("[Boo:AssetManager]::Unload asset function not yet implemented");
	}
	/**
	 * @brief 克隆材质
	 */
	MaterialAsset *AssetManager::cloneMaterial(MaterialAsset *material)
	{
		if (!material)
			return nullptr;
		MaterialAsset *cloneMaterialAsset = new MaterialAsset(this);
		cloneMaterialAsset->create(material);
		return cloneMaterialAsset;
	}
	/**
	 * @brief 创建新的网格资产
	 */
	MeshAsset *AssetManager::newMesh()
	{
		return new MeshAsset(this);
	}

	void AssetManager::update(float deltaTime)
	{
		this->_assetsLoad->update(deltaTime);
	}

	AssetManager::~AssetManager()
	{
		delete this->_assetsLoad;
		delete this->_assetsCache;
		delete this->_assetsBuiltin;
	}

} // namespace Boo