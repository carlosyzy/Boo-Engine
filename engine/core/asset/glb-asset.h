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
	// glb中的节点结构
	struct FAssetModelNode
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
		 * 相对场景的路径
		 */
		std::string path;
		/**
		 * 网格UUID列表
		 * 空字符串表示没有网格
		 */
		std::string meshUuid;
		/**
		 * 材质UUID列表
		 * 空字符串表示没有材质
		 */
		std::vector<uint32_t> materialIndexs;
		/**
		 * 子节点
		 */
		std::vector<FAssetModelNode> children;
	};
}

namespace Boo
{
	class MeshAsset;
	class TextureAsset;
	class MaterialAsset;
	class AssetManager;
	class GLBAsset : public Asset
	{
	private:
		/**
		 * 根节点
		 */
		FAssetModelNode _root;
		/**
		 * 贴图索引映射
		 * key: 贴图索引
		 * value: 贴图UUID
		 */
		std::vector<TextureAsset *> _textureMap;
		void _parseTextures(const tg3_model *model);
		/**
		 * 材质索引映射
		 */
		std::vector<FAssetGlftMaterial *> _materialMap;
		// void _parseMaterials(const tg3_model *model);
		/**
		 * 网格索引映射
		 */
		std::vector<MeshAsset *> _meshMap;
		// void _parseMeshes(const tg3_model *model);
		// void _parsePrimitive(const tg3_model *model, const tg3_primitive *prim, FMeshPrimitive &primitiveData);
		// void readAccessorAsFloats(const tg3_model *model, const tg3_accessor *acc, std::vector<float> &out);
		// void readAccessorAsUint32(const tg3_model *model, const tg3_accessor *acc, std::vector<uint32_t> &out);

		// void _parseScenes(const tg3_model *model);
		// void _parseNode(FAssetModelNode &parent, const tg3_model *model, int32_t nodeIdx);
		// void _parseNodeTransformMatrix(const tg3_node *node, Mat4 &mat);

	public:
		GLBAsset(AssetManager *manager);
		GLBAsset(AssetManager *manager, std::string path, std::string name);
		// void create(const std::vector<uint8_t> &bytes);
		// const FAssetModelNode &getRoot();
		// const std::vector<MeshAsset *> &getMeshs();
		// const std::vector<TextureAsset *> &getTextures();
		// const std::vector<FAssetGlftMaterial *> &getMaterials();
		void destroy() override;
		~GLBAsset();
	};

} // namespace Boo

// #include <fastgltf/glm_element_traits.hpp>
// 参考: https://fastgltf.readthedocs.io/latest/guides.html#iterating-over-the-node-hierarchy