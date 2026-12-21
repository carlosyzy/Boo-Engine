#pragma once
#include "core/asset/asset.h"
#include "core/util/json-util.h"
#include <filesystem>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>


namespace Boo::AssetBuiltinTexture {
	const std::string Alpha = "builtin::alpha.png";
	const std::string Default = "builtin::default.png";
	const std::string Splash = "builtin::splash.png";
	const std::string Particle = "builtin::particle.png";
} // namespace Boo::AssetBuiltinTexture
namespace Boo::AssetBuiltinShader {
	const std::string UIVert = "builtin::ui.vert";
	const std::string UIFrag = "builtin::ui.frag";
	const std::string UIMaskVert = "builtin::ui-mask.vert";
	const std::string UIMaskFrag = "builtin::ui-mask.frag";
	const std::string UITrailVert = "builtin::ui-trail.vert";
	const std::string UITrailFrag = "builtin::ui-trail.frag";
	const std::string UnlitVert = "builtin::unlit.vert";
	const std::string UnlitFrag = "builtin::unlit.frag";
} // namespace Boo::AssetBuiltinShader
namespace Boo::AssetBuiltinMaterial {
	const std::string UI = "builtin::ui.mtl";
	const std::string UIMaskAdd = "builtin::ui-mask-add.mtl";
	const std::string UIMaskSub = "builtin::ui-mask-sub.mtl";
	const std::string UITrail = "builtin::ui-trail.mtl";
	const std::string Unlit = "builtin::unlit.mtl";
} // namespace Boo::AssetBuiltinMaterial
namespace Boo::AssetBuiltinMesh {
	const std::string UI = "builtin::ui.mesh";
	const std::string Cube = "builtin::cube.mesh";
	const std::string Sphere = "builtin::sphere.mesh";
	const std::string Cylinder = "builtin::cylinder.mesh";
	const std::string Capsule = "builtin::capsule.mesh";
	const std::string Plane = "builtin::plane.mesh";
	const std::string Bone = "builtin::bone.mesh";
}
namespace Boo::AssetBuiltinFont {
	const std::string Font = "builtin::bmfont.fnt";
	const std::string FontAtlas = "builtin::bmfont.png";
} // namespace Boo::AssetBuiltinFont
namespace Boo {
	class AssetLoad;
	class AssetCache;
	class AssetBuiltin;
	class Asset;
	class AssetTask;
	class SceneAsset;
	class MaterialAsset;
	class MeshAsset;
	class JsonAsset;
	class FileLoader;

	/**
	 * @brief 资产管理器
	 */
	class AssetManager {
	private:
		FileLoader* _loader;
		/**
		 * @brief 资产加载器
		 */
		AssetLoad* _assetsLoad;
		/**
		 * @brief 资产缓存
		 */
		AssetCache* _assetsCache;

		AssetBuiltin* _assetsBuiltin;
		/**
		 * @brief 资产配置
		 */
		json _setting;
		/**
		 * @brief 加载资产配置
		 */
		void _loadSetting();

	public:
		AssetManager(FileLoader* loader);
		void setMaxLoadCount(int count);
		AssetLoad* getAssetsLoad();
		AssetCache* getAssetsCache();
		FileLoader* getFileLoader();
		/**
		 * @brief 获取资产配置
		 */
		const json& getSetting();
		/**
		 * @brief 加载资产
		 */
		Asset* loadAsset(const std::string& path);
		/**
		 * @brief 异步加载资产
		 */
		int asyncLoadAsset(const std::string& path,
			std::function<void(Asset*)> callback);
		int asyncLoadAssets(
			const std::vector<std::string>& paths,
			std::function<void(std::vector<Asset*>)> completeCallback);
		int asyncLoadAssets(
			const std::vector<std::string>& paths,
			std::function<void(int, int)> progressCallback,
			std::function<void(std::vector<Asset*>)> completeCallback);

		/**
		 * @brief 异步加载资产目录
		 * @param path 资产目录路径
		 * @param callback 加载完成回调
		 * @return int 任务ID
		 */
		int asyncLoadAssetDir(
			const std::string& path,
			std::function<void(std::vector<Asset*>)> completeCallback);
		int asyncLoadAssetDir(
			const std::string& path, std::function<void(int, int)> progressCallback,
			std::function<void(std::vector<Asset*>)> completeCallback);
		/**
		 * @brief 移除异步加载回调
		 */
		void removeAsyncLoadCall(int taskID);
		/**
		 * @brief 获取资产
		 */
		Asset* getAsset(const std::string& path, bool loadIfNotFound = false);
		/**
		 * @brief 卸载资产
		 */
		void unloadAsset(const std::string& path);
		/**
		 * @brief 克隆材质
		 */
		MaterialAsset* cloneMaterial(MaterialAsset* material);
		/**
		 * @brief 克隆材质
		 */
		MeshAsset* newMesh();

		void update(float deltaTime);

		~AssetManager();
	};

} // namespace Boo
