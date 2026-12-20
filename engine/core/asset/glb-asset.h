#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <memory>
#include <variant>
#include "tiny_gltf_v3.h"
#include "core/asset/asset.h"
// https://gitcode.com/gh_mirrors/ti/tinygltf/tree/release
namespace Boo
{
	enum class ERendererType : int;
	enum class ERendererCullMode : int;
	struct FMeshPrimitive;
	/**
	 * @brief glb/gltf模型子带材质属性
	 */
	struct FAssetGlftMaterial
	{
		std::string name;
		ERendererType rendererType;
		float alphaCull;
		ERendererCullMode cullMode;
		float baseColor[4];
		std::string baseTexture;
		float metallic;
		float roughness;
		std::string metallicRoughnessTexture;
		float normalScale;
		std::string normalTexture;
		float occlusionStrength;
		std::string occlusionTexture;
		std::string emissionTexture;
		float emissionFactor[3];
	};
	/**
	 * @brief glb模型节点数据
	 */
	struct FGlbNode
	{
		/**
		 * 节点名称
		 */
		std::string name;
		/**
		 * 本地变换矩阵
		 */
		Mat4 local;
		/**
		 * 网格UUID列表
		 * 空字符串表示没有网格
		 */
		int32_t meshIndex;
		/**
		 * 材质索引列表
		 * 紺列表表示没有材质
		 */
		std::vector<int32_t> materialIndexs;
		/**
		 * 相对场景的路径
		 */
		std::string path;
		/**
		 * 蒂索引
		 */
		int32_t skinIndex;
		/**
		 * 父节点索引
		 */
		int32_t parentIdx;
	};
	/**
	 * @brief glb模型场景层级
	 */
	struct FGlbNodeTree
	{
		int32_t nodeIdx;
		/**
		 * 子节点
		 * 子节点索引列表
		 * 紺列表表示没有子节点
		 */
		std::vector<FGlbNodeTree> children;
	};
}

namespace Boo
{
	class MeshAsset;
	class TextureAsset;
	class MaterialAsset;
	class SkeletonAsset;
	class AnimationAsset;
	class AssetManager;
	class GLBAsset : public Asset
	{
	private:
		/**
		 * 根节点
		 */

		/**
		 * 网格索引映射
		 */
		std::vector<MeshAsset *> _meshAssets;
		void _parseMeshes(const tg3_model *model);
		void _parsePrimitive(const tg3_model *model, const tg3_primitive *prim, FMeshPrimitive &primitiveData);
		void _readAccessorAsFloats(const tg3_model *model, const tg3_accessor *acc, std::vector<float> &out);
		void _readAccessorAsUint32(const tg3_model *model, const tg3_accessor *acc, std::vector<uint32_t> &out);
		/**
		 * 解析节点列表
		 */
		std::vector<FGlbNode> _nodes;
		void _parseNodes(const tg3_model *model);
		// 解析场景
		FGlbNodeTree _sceneTree;
		void _parseScenes(const tg3_model *model);
		void _parseSceneNode(FGlbNodeTree &parent, const tg3_model *model, int32_t nodeIdx);

		void _parseNodeTransformMatrix(const tg3_node *node, Mat4 &mat);
		/**
		 * 贴图索引映射
		 * key: 贴图索引
		 * value: 贴图UUID
		 */
		std::vector<TextureAsset *> _textureAssets;
		void _parseTextures(const tg3_model *model);
		/**
		 * 材质索引映射
		 */
		std::vector<FAssetGlftMaterial *> _materialAssets;
		void _parseMaterials(const tg3_model *model);
		/**
		 * 解析蒙皮索引映射
		 */
		std::vector<SkeletonAsset *> _skeletonAssets;
		std::vector<int32_t> _skeletonRoots;
		void _parseSkins(const tg3_model *model);
		/**
		 * 解析动画索引映射
		 */
		std::vector<AnimationAsset *> _animationAssets;
		void _parseAnimations(const tg3_model *model);

	public:
		GLBAsset(AssetManager *manager);
		GLBAsset(AssetManager *manager, std::string path, std::string name);
		void create(const std::vector<uint8_t> &bytes);
		const std::vector<FGlbNode> &getNodes();
		const FGlbNodeTree &getSceneTree();

		const std::vector<MeshAsset *> &getMeshAssets();
		const std::vector<TextureAsset *> &getTextureAssets();
		const std::vector<FAssetGlftMaterial *> &getMaterialAssets();
		const std::vector<SkeletonAsset *> &getSkeletonAssets();
		const std::vector<int32_t> &getSkeletonRoots();
		const std::vector<AnimationAsset *> &getAnimationAssets();

		void destroy() override;
		~GLBAsset();
	};

} // namespace Boo

// #include <fastgltf/glm_element_traits.hpp>
// 参考: https://fastgltf.readthedocs.io/latest/guides.html#iterating-over-the-node-hierarchy