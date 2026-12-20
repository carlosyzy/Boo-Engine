#include "glb-asset.h"
#include "log.h"
#include "core/asset/asset-manager.h"
#include "core/math/vec3.h"
#include "core/math/quat.h"
#include "core/math/mat4.h"
#include "core/util/time-util.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/texture-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/skeleton-asset.h"
#include "core/asset/animation-asset.h"
#include <algorithm>
#include <array>
#include <cmath>

static const uint64_t FUZZ_MEMORY_BUDGET = 64ULL * 1024 * 1024;
namespace Boo
{
	GLBAsset::GLBAsset(AssetManager* manager) : Asset(manager),
		_meshAssets({}),
		_textureAssets({}),
		_materialAssets({}),
		_skeletonAssets({}),
		_animationAssets({})
	{
		this->_type = EAssetType::GLB;
	}
	GLBAsset::GLBAsset(AssetManager* manager, std::string path, std::string name) : Asset(manager, path, name),
		_meshAssets({}),
		_textureAssets({}),
		_materialAssets({}),
		_skeletonAssets({}),
		_animationAssets({})
	{
		this->_type = EAssetType::GLB;
	}
	void GLBAsset::create(const std::vector<uint8_t>& bytes)
	{
		long long parseStart = TimeUtil::nowTime();
		// 解析glb文件 声明解析选项结构体。
		tg3_parse_options opts;
		// 保持图像通道数 保留图像原始通道数，不强制转为 RGBA 格式
		opts.preserve_image_channels = 1;
		// 不跳过图像解码。设为 1 才会完全跳过解码器，用于处理不可信输入时。
		opts.images_as_is = 0;
		// 声明结构化错误栈，用于收集解析过程中的错误信息
		tg3_error_stack errors;
		// 声明模型结构体，最终存放解析结果
		tg3_model model;
		// 初始化解析选项结构体
		tg3_parse_options_init(&opts);
		// 初始化错误栈结构体
		tg3_error_stack_init(&errors);

		tg3_error_code err = tg3_parse_glb(&model, &errors, bytes.data(), (uint64_t)bytes.size(), "", 0, &opts);
		if (err != TG3_OK)
		{
			for (uint32_t i = 0; i < errors.count; i++)
			{
				const auto& entry = errors.entries[i];
				const char* message = entry.message ? entry.message : "No parser details";
				if (entry.severity == TG3_SEVERITY_ERROR)
					LOGE("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
				else if (entry.severity == TG3_SEVERITY_WARNING)
					LOGW("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
				else
					LOGI("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
			}
		}
		this->_parseNodes(&model);
		this->_parseScenes(&model);
		this->_parseMeshes(&model);
		this->_parseTextures(&model);
		this->_parseMaterials(&model);
		this->_parseSkins(&model);
		this->_parseAnimations(&model);

		tg3_model_free(&model);
		tg3_error_stack_free(&errors);
		long long parseDuration = TimeUtil::nowTime() - parseStart;
		LOGI("[Boo:GLBAsset]::Parse duration: %lld ms", parseDuration);
	}

	void GLBAsset::_parseNodes(const tg3_model* model)
	{
		this->_nodes.clear();
		// 解析所有节点
		uint32_t nodes_count = model->nodes_count;
		for (uint32_t i = 0; i < nodes_count; i++)
		{
			const tg3_node* node = &model->nodes[i];
			FGlbNode nodeData = {};
			nodeData.name = std::string(node->name.data, node->name.len);
			this->_parseNodeTransformMatrix(node, nodeData.local);
			nodeData.meshIndex = -1;
			nodeData.parentIdx = -1;
			nodeData.materialIndexs.clear();

			int32_t skinIndex = node->skin;
			nodeData.skinIndex = skinIndex;
			if (node->mesh >= 0)
			{
				int32_t meshIndex = node->mesh;
				if (meshIndex >= 0 && meshIndex < model->meshes_count)
				{
					nodeData.meshIndex = meshIndex;
					const tg3_mesh* mesh = &model->meshes[meshIndex];
					nodeData.materialIndexs.resize(mesh->primitives_count, -1);
					for (uint32_t i = 0; i < mesh->primitives_count; i++)
					{
						const tg3_primitive* prim = &mesh->primitives[i];
						int32_t materialIndex = prim->material;
						nodeData.materialIndexs[i] = materialIndex;
					}
				}
			}
			this->_nodes.push_back(nodeData);
		}
	}

	void GLBAsset::_parseScenes(const tg3_model* model)
	{
		this->_sceneTree = {};
		this->_sceneTree.nodeIdx = -1;
		// 解析场景
		const tg3_scene* scene = &model->scenes[0];

		// 遍历场景中的所有根节点
		for (uint32_t i = 0; i < scene->nodes_count; i++)
		{
			int32_t nodeIdx = scene->nodes[i];
			if (nodeIdx >= 0 && nodeIdx < model->nodes_count)
			{
				this->_parseSceneNode(this->_sceneTree, model, nodeIdx);
			}
		}
	}
	void GLBAsset::_parseSceneNode(FGlbNodeTree& parent, const tg3_model* model, int32_t nodeIdx)
	{
		if (nodeIdx < 0 || nodeIdx >= (int32_t)model->nodes_count)
		{
			return;
		}
		// 解析父节点路径
		std::string parentPath = "";
		if (parent.nodeIdx >= 0 && parent.nodeIdx < this->_nodes.size())
		{
			parentPath = this->_nodes[parent.nodeIdx].path + "/";
		}
		else {
			parentPath = "";
		}

		const tg3_node* node = &model->nodes[nodeIdx];
		// 更新节点路径
		this->_nodes[nodeIdx].path = parentPath + this->_nodes[nodeIdx].name;
		this->_nodes[nodeIdx].parentIdx = parent.nodeIdx;

		FGlbNodeTree treeData = {};
		treeData.nodeIdx = nodeIdx;
		// 递归解析子节点
		for (uint32_t i = 0; i < node->children_count; i++)
		{
			int32_t childIdx = node->children[i];
			if (childIdx >= 0 && childIdx < (int32_t)model->nodes_count)
			{
				this->_parseSceneNode(treeData, model, childIdx);
			}
		}
		parent.children.push_back(treeData);
	}
	void GLBAsset::_parseMeshes(const tg3_model* model)
	{
		uint32_t meshCount = model->meshes_count;
		this->_meshAssets.resize(meshCount);
		for (uint32_t mesh_idx = 0; mesh_idx < meshCount; mesh_idx++)
		{
			const tg3_mesh* mesh = &model->meshes[mesh_idx];
			std::string meshName(mesh->name.data, mesh->name.len);
			// 解析基元
			uint32_t primitives_count = mesh->primitives_count;
			std::vector<FMeshPrimitive> primitives;
			primitives.resize(primitives_count);
			// 遍历网格中的每个基元
			for (uint32_t prim_idx = 0; prim_idx < primitives_count; prim_idx++)
			{
				FMeshPrimitive primitive;
				primitive.index = prim_idx;
				primitive.mode = EMeshMode::Model;
				const tg3_primitive* prim = &mesh->primitives[prim_idx];
				this->_parsePrimitive(model, prim, primitive);
				primitives[prim_idx] = primitive;
				// std::cout << "prim_idx: " << prim_idx << std::endl;
				// std::cout << "prim->positions_count: " << primitive._positions.size() << std::endl;
				// std::cout << "prim->normals_count: " << primitive._normals.size() << std::endl;
				// std::cout << "prim->uvs_count: " << primitive._uvs.size() << std::endl;
				// std::cout << "prim->uvs1_count: " << primitive._uvs1.size() << std::endl;
				// std::cout << "prim->uvs2_count: " << primitive._uvs2.size() << std::endl;
				// std::cout << "prim->colors_count: " << primitive._colors.size() << std::endl;
				// std::cout << "prim->tangents_count: " << primitive._tangents.size() << std::endl;
				// std::cout << "prim->indices_count: " << primitive._indices.size() << std::endl;
			}
			std::string meshPath = "private::" + (std::filesystem::path(this->_path).parent_path() / (this->_name + ":" + meshName)).string();
			MeshAsset* meshAsset = new MeshAsset(this->_manager, meshPath, meshName);
			meshAsset->create(primitives);
			this->_meshAssets[mesh_idx] = meshAsset;
		}
    }

    void GLBAsset::_parsePrimitive(const tg3_model *model, const tg3_primitive *prim,
                                   FMeshPrimitive &primitiveData)
    {
        std::map<std::string, std::vector<uint32_t>> jointSets;
        std::map<std::string, std::vector<float>> weightSets;
        const uint32_t attributes_count = prim->attributes_count;
        for (uint32_t attribute_index = 0; attribute_index < attributes_count; attribute_index++)
        {
            const tg3_str_int_pair *attribute = &prim->attributes[attribute_index];
            std::string key(attribute->key.data, attribute->key.len);
            int accessorIndex = attribute->value;
            // 解析accessor(存储位置)
            const tg3_accessor *acc = &model->accessors[accessorIndex];
            if (key == "POSITION")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._positions);
            }
            else if (key == "NORMAL")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._normals);
            }
            else if (key == "TEXCOORD_0")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._uvs);
            }
            else if (key == "TEXCOORD_1")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._uvs1);
            }
            else if (key == "TEXCOORD_2")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._uvs2);
            }
            else if (key == "TANGENT")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._tangents);
            }
            else if (key == "COLOR_0")
            {
                this->_readAccessorAsFloats(model, acc, primitiveData._colors);
            }
            else if (key.rfind("JOINTS_", 0) == 0)
            {
                this->_readAccessorAsUint32(model, acc, jointSets[key.substr(7)]);
            }
            else if (key.rfind("WEIGHTS_", 0) == 0)
            {
                this->_readAccessorAsFloats(model, acc, weightSets[key.substr(8)]);
                // 当前读取器已经处理 UBYTE / 255，
                // 这里补充 normalized USHORT。
                if (acc->component_type == TG3_COMPONENT_TYPE_UNSIGNED_SHORT && acc->normalized)
                {
                    for (float &weight : weightSets[key.substr(8)])
                    {
                        weight /= 65535.f;
                    }
                }
            }
        }
        // 填充缺失的属性数据
        uint64_t positionCount = primitiveData._positions.size() / 3;
        bool validSkin = jointSets.size() == weightSets.size();
        for (const auto &[key, values] : jointSets)
        {
            auto weights = weightSets.find(key);
            if (weights == weightSets.end() || values.size() != positionCount * 4 ||
                weights->second.size() != values.size())
            {
                validSkin = false;
            }
        }
        if (validSkin && !jointSets.empty())
        {
            for (size_t v = 0; v < positionCount; ++v)
            {
                for (const auto &[key, values] : jointSets)
                {
                    const auto &weights = weightSets.at(key);
                    for (size_t k = 0; k < 4; ++k)
                    {
                        primitiveData._joints.push_back(values[v * 4 + k]);
                        primitiveData._weights.push_back(weights[v * 4 + k]);
                    }
                }
            }
        }
        else if (!validSkin)
        {
            LOGE("GLBAsset: invalid skin attributes");
        }

        if (primitiveData._normals.empty())
        {
            primitiveData._normals.resize(positionCount * 3, 0.0f);
        }
        if (primitiveData._uvs.empty())
        {
            primitiveData._uvs.resize(positionCount * 2, 0.0f);
        }
        if (primitiveData._uvs1.empty())
        {
            primitiveData._uvs1.resize(positionCount * 2, 0.0f);
        }
        if (primitiveData._uvs2.empty())
        {
            primitiveData._uvs2.resize(positionCount * 2, 0.0f);
        }
        if (primitiveData._colors.empty())
        {
            primitiveData._colors.resize(positionCount * 4, 0.0f);
        }
        if (primitiveData._tangents.empty())
        {
            primitiveData._tangents.resize(positionCount * 4, 0.0f);
        }
        if (primitiveData._joints.empty())
        {
            primitiveData._joints.resize(positionCount * 4, 0);
        }
        if (primitiveData._weights.empty())
        {
            primitiveData._weights.resize(positionCount * 4, 0.0f);
        }
        // 填充索引数据
        int32_t indicesIndex = prim->indices;
        if (indicesIndex >= 0)
        {
            const tg3_accessor *indices_acc = &model->accessors[indicesIndex];
            this->_readAccessorAsUint32(model, indices_acc, primitiveData._indices);
        }
        else
        {
            LOGW("[Boo:GLBAsset]::Primitive indices empty, using position indices instead");
            primitiveData._indices.resize(positionCount);
            for (uint64_t i = 0; i < positionCount; i++)
            {
                primitiveData._indices[i] = (uint32_t)i;
            }
        }
    }

    void GLBAsset::_parseTextures(const tg3_model* model)
	{
		uint32_t textureCount = model->textures_count;
		this->_textureAssets.resize(textureCount, nullptr);
		for (uint32_t i = 0; i < textureCount; i++)
		{
			const tg3_texture* texture = &model->textures[i];
			// 获取源图像索引
			int32_t image_idx = texture->source;
			int32_t sampler_idx = texture->sampler;
			if (image_idx >= 0)
			{
				const tg3_image* image = &model->images[image_idx];
				uint32_t bufferViewIndex = image->buffer_view;
				if (bufferViewIndex >= 0)
				{
					const tg3_buffer_view* bufferView = &model->buffer_views[bufferViewIndex];
					const tg3_buffer* buffer = &model->buffers[bufferView->buffer];
					const uint8_t* imageData = buffer->data.data + bufferView->byte_offset;
					size_t imageSize = bufferView->byte_length;
					std::string textureName = image->name.data;
					std::string texturePath = this->_path + ":" + textureName;
					TextureAsset* texture = new TextureAsset(this->_manager, texturePath, textureName);
					texture->create(imageData, imageSize, ETextureFormat::R8G8B8A8_SRGB);
					this->_textureAssets[i] = texture;
				}
			}
		}
	}

	void GLBAsset::_parseMaterials(const tg3_model* model)
	{
		uint32_t materialCount = model->materials_count;
		this->_materialAssets.resize(materialCount);
		for (uint32_t i = 0; i < materialCount; i++)
		{
			FAssetGlftMaterial* assetMaterial = new FAssetGlftMaterial();
			const tg3_material* material = &model->materials[i];
			std::string materialName(material->name.data, material->name.len);
			assetMaterial->name = materialName;
			// 解析透明材质
			if (material->alpha_mode.data)
			{
				if (tg3_str_equals_cstr(material->alpha_mode, "BLEND"))
				{
					assetMaterial->rendererType = ERendererType::Transparent;
				}
				else
				{
					assetMaterial->rendererType = ERendererType::Opaque;
				}
			}
			// 解析双面材质
			if (material->double_sided == 1)
			{
				assetMaterial->cullMode = ERendererCullMode::None;
			}
			else
			{
				assetMaterial->cullMode = ERendererCullMode::Back;
			}
			// alphaCut
			assetMaterial->alphaCull = material->alpha_cutoff;
			const tg3_pbr_metallic_roughness* pbrMetallicRoughness = &material->pbr_metallic_roughness;
			// 解析基础颜色
			assetMaterial->baseColor[0] = pbrMetallicRoughness->base_color_factor[0];
			assetMaterial->baseColor[1] = pbrMetallicRoughness->base_color_factor[1];
			assetMaterial->baseColor[2] = pbrMetallicRoughness->base_color_factor[2];
			assetMaterial->baseColor[3] = pbrMetallicRoughness->base_color_factor[3];
			// 基础纹理
			const tg3_texture_info* baseColorTexture = &pbrMetallicRoughness->base_color_texture;
			if (baseColorTexture->index >= 0)
			{
				TextureAsset* textureAsset = this->_textureAssets[baseColorTexture->index];
				assetMaterial->baseTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
			}
			// 解析金属度
			assetMaterial->metallic = pbrMetallicRoughness->metallic_factor;
			// 解析粗糙度
			assetMaterial->roughness = pbrMetallicRoughness->roughness_factor;
			// 金属粗糙度纹理
			const tg3_texture_info* roughnessTexture = &pbrMetallicRoughness->metallic_roughness_texture;
			if (roughnessTexture->index >= 0)
			{
				TextureAsset* textureAsset = this->_textureAssets[roughnessTexture->index];
				assetMaterial->metallicRoughnessTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
			}
			// 法线纹理
			const tg3_normal_texture_info* normalTexture = &material->normal_texture;
			assetMaterial->normalScale = normalTexture->scale;
			if (normalTexture->index >= 0)
			{
				TextureAsset* textureAsset = this->_textureAssets[normalTexture->index];
				assetMaterial->normalTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
			}
			// 遮挡纹理
			const tg3_occlusion_texture_info* occlusionTexture = &material->occlusion_texture;
			assetMaterial->occlusionStrength = occlusionTexture->strength;
			if (occlusionTexture->index >= 0)
			{
				TextureAsset* textureAsset = this->_textureAssets[occlusionTexture->index];
				assetMaterial->occlusionTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
			}
			// 自发光
			//  解析自发光因子
			assetMaterial->emissionFactor[0] = material->emissive_factor[0];
			assetMaterial->emissionFactor[1] = material->emissive_factor[1];
			assetMaterial->emissionFactor[2] = material->emissive_factor[2];
			// 发光纹理
			const tg3_texture_info* emissionTexture = &material->emissive_texture;
			if (emissionTexture->index >= 0)
			{
				TextureAsset* textureAsset = this->_textureAssets[emissionTexture->index];
				assetMaterial->emissionTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
			}
			this->_materialAssets[i] = assetMaterial;
		}
    }

    void GLBAsset::_parseSkins(const tg3_model *model)
    {
        uint32_t skinCount = model->skins_count;
        this->_skeletonAssets.resize(skinCount, nullptr);
        this->_skeletonRoots.resize(skinCount, -1);
        for (uint32_t i = 0; i < skinCount; i++)
        {
            SkeletonAsset *skeletonAsset = new SkeletonAsset(this->_manager);
            this->_skeletonAssets[i] = skeletonAsset;
            const tg3_skin *skin = &model->skins[i];
            std::string skinName(skin->name.data, skin->name.len);
            skeletonAsset->setName(skinName.empty() ? "skeleton" + std::to_string(i) : skinName);
            // 解析关节
            uint32_t joints_count = skin->joints_count;
            std::vector<FSkeletonJoint> joints(joints_count);
            for (uint32_t j = 0; j < joints_count; j++)
            {
                const int32_t joint = skin->joints[j];
                if (joint < 0 || size_t(joint) >= _nodes.size())
                {
                    joints.clear();
                    break;
                }
                FGlbNode &node = this->_nodes[joint];
                FSkeletonJoint jointData;
                jointData.name = node.name;
                jointData.path = node.path;
                joints[j] = jointData;
            }

            if (joints.empty())
            {
                continue;
            }
            // 获取骨骼根节点
            const int32_t nodeCount = static_cast<int32_t>(this->_nodes.size());
            int32_t skeleton = skin->skeleton;
            // 未指定 skeleton 时，查找全部关节的最近公共祖先。
            if (skeleton < 0 && skin->joints_count > 0)
            {
                int32_t candidate = skin->joints[0];
                // 从第一个关节自身开始，逐级向上查找。
                for (int32_t step = 0; candidate >= 0 && candidate < nodeCount && step < nodeCount;
                     ++step)
                {
                    bool coversAllJoints = true;
                    for (uint32_t j = 0; j < skin->joints_count; ++j)
                    {
                        int32_t current = skin->joints[j];
                        bool found = false;
                        // 检查候选节点是否为当前关节自身或其祖先。
                        for (int32_t depth = 0;
                             current >= 0 && current < nodeCount && depth < nodeCount; ++depth)
                        {
                            if (current == candidate)
                            {
                                found = true;
                                break;
                            }
                            current = this->_nodes[current].parentIdx;
                        }

                        if (!found)
                        {
                            coversAllJoints = false;
                            break;
                        }
                    }
                    if (coversAllJoints)
                    {
                        skeleton = candidate;
                        break;
                    }
                    candidate = this->_nodes[candidate].parentIdx;
                }
            }
            // 保存当前 skin 对应的根节点索引。
            if (skeleton >= 0 && skeleton < nodeCount)
            {
                this->_skeletonRoots[i] = skeleton;
            }
            else
            {
                this->_skeletonRoots[i] = -1;
                LOGE("[Boo:GLBAsset]::Cannot find skeleton root for skin %u", i);
            }
            if (_skeletonRoots[i] < 0)
            {
                continue;
            }
            const auto &rootPath = _nodes[_skeletonRoots[i]].path;
            const auto &rootName = _nodes[_skeletonRoots[i]].name;
            for (auto &joint : joints)
            {
                if (joint.path == rootPath)
                {
                    joint.path = rootName;
                }
                else if (joint.path.rfind(rootPath + "/", 0) == 0)
                {
                    joint.path = rootName + joint.path.substr(rootPath.size());
                }
                else
                {
                    LOGE("Skin joint is outside skeleton root");
                    joints.clear();
                    break;
                }
            }
            if (joints.empty())
            {
                continue;
            }
            if (skin->inverse_bind_matrices >= 0)
            {
                if (static_cast<uint32_t>(skin->inverse_bind_matrices) >= model->accessors_count)
                {
                    continue;
                }
                const auto *accessor = &model->accessors[skin->inverse_bind_matrices];
                std::vector<float> matrices;
                if (accessor->component_type != TG3_COMPONENT_TYPE_FLOAT ||
                    tg3_num_components(accessor->type) != 16)
                {
                    continue;
                }
                _readAccessorAsFloats(model, accessor, matrices);
                if (matrices.size() < joints.size() * 16)
                {
                    continue;
                }
                for (size_t j = 0; j < joints.size(); ++j)
                {
                    std::array<float, 16> matrix;
                    std::copy_n(matrices.begin() + j * 16, 16, matrix.begin());
                    joints[j].inverseBindMatrix.set(matrix);
                }
            }
            skeletonAsset->create(joints);
        }
    }

    /**
     * 解析动画索引映射
     */
    void GLBAsset::_parseAnimations(const tg3_model *model)
    {
        _animationAssets.resize(model->animations_count, nullptr);
        for (uint32_t i = 0; i < model->animations_count; ++i)
        {
            const auto &animation = model->animations[i];
            std::vector<FAnimationChannel> channels;
            for (uint32_t j = 0; j < animation.channels_count; ++j)
            {
                const auto &source = animation.channels[j];
                if (source.target.node < 0 || size_t(source.target.node) >= _nodes.size() ||
                    source.sampler < 0 || uint32_t(source.sampler) >= animation.samplers_count)
                {
                    continue;
                }
                const auto &sampler = animation.samplers[source.sampler];
                if (sampler.input < 0 || sampler.output < 0 ||
                    uint32_t(sampler.input) >= model->accessors_count ||
                    uint32_t(sampler.output) >= model->accessors_count)
                {
                    continue;
                }
                FAnimationChannel channel;
                channel.path = _nodes[source.target.node].path;
                std::string target(source.target.path.data, source.target.path.len);
                FAnimationSampler *output = nullptr;
                if (target == "translation")
                {
                    output = &channel.position;
                }
                else if (target == "rotation")
                {
                    output = &channel.rotation;
                }
                else if (target == "scale")
                {
                    output = &channel.scale;
                }
                else if (target == "weights")
                {
                    output = &channel.weight;
                }
                if (!output)
                {
                    continue;
                }
                output->interpolation =
                    std::string(sampler.interpolation.data, sampler.interpolation.len);
                if (output->interpolation.empty())
                {
                    output->interpolation = "LINEAR";
                }
                _readAccessorAsFloats(model, &model->accessors[sampler.input], output->times);
                _readAccessorAsFloats(model, &model->accessors[sampler.output], output->values);
                channels.push_back(std::move(channel));
            }
            auto *asset = new AnimationAsset(_manager);
            asset->setName(std::string(animation.name.data, animation.name.len));
            asset->create(channels);
            _animationAssets[i] = asset;
        }
    }
    void GLBAsset::_readAccessorAsFloats(const tg3_model* model, const tg3_accessor* acc, std::vector<float>& out)
	{
		// 解析buffer_view(缓冲区视图)
		const tg3_buffer_view* bufferView = &model->buffer_views[acc->buffer_view];
		// 解析buffer(缓冲区)
		const tg3_buffer* buffer = &model->buffers[bufferView->buffer];
		const uint8_t* dataAddress = (const uint8_t*)(buffer->data.data + bufferView->byte_offset + acc->byte_offset);
		int32_t comp_size = tg3_component_size(acc->component_type);
		int32_t num_comps = tg3_num_components(acc->type);
		int32_t byte_stride = tg3_accessor_byte_stride(acc, bufferView);
		if (comp_size < 0 || num_comps < 0 || byte_stride < 0)
		{
			LOGW("[Boo:GLBAsset]::Invalid accessor parameters");
			return;
		}
		// 存储数量
		const uint64_t count = acc->count;
		uint64_t total_size = count * num_comps;
		out.resize(total_size);
		// 解析数据
		for (uint64_t i = 0; i < count; i++)
		{
			const uint8_t* element_ptr = dataAddress + i * byte_stride;
			for (int j = 0; j < num_comps; j++)
			{
				switch (acc->component_type)
				{
				case TG3_COMPONENT_TYPE_BYTE:
				{
					const int8_t* ptr = (const int8_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:
				{
					const uint8_t* ptr = (const uint8_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j] / 255.0f;
					break;
				}
				case TG3_COMPONENT_TYPE_SHORT:
				{
					const int16_t* ptr = (const int16_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_UNSIGNED_SHORT:
				{
					const uint16_t* ptr = (const uint16_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_INT:
				{
					const int32_t* ptr = (const int32_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_UNSIGNED_INT:
				{
					const uint32_t* ptr = (const uint32_t*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_FLOAT:
				{
					const float* ptr = (const float*)element_ptr;
					out[i * num_comps + j] = ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_DOUBLE:
				{
					const double* ptr = (const double*)element_ptr;
					out[i * num_comps + j] = (float)ptr[j];
					break;
				}
				default:
					out[i * num_comps + j] = 0.0f;
					break;
				}
			}
		}
	}

	void GLBAsset::_readAccessorAsUint32(const tg3_model* model, const tg3_accessor* acc, std::vector<uint32_t>& out)
	{
		// 解析buffer_view(缓冲区视图)
		const tg3_buffer_view* bufferView = &model->buffer_views[acc->buffer_view];
		// 解析buffer(缓冲区)
		const tg3_buffer* buffer = &model->buffers[bufferView->buffer];
		const uint8_t* dataAddress = (const uint8_t*)(buffer->data.data + bufferView->byte_offset + acc->byte_offset);
		int32_t comp_size = tg3_component_size(acc->component_type);
		int32_t num_comps = tg3_num_components(acc->type);
		int32_t byte_stride = tg3_accessor_byte_stride(acc, bufferView);
		if (comp_size < 0 || num_comps < 0 || byte_stride < 0)
		{
			LOGW("[Boo:GLBAsset]::Invalid accessor parameters");
			return;
		}
		// 存储数量
		const uint64_t count = acc->count;
		uint64_t total_size = count * num_comps;
		out.resize(total_size);
		// 解析数据
		for (uint64_t i = 0; i < count; i++)
		{
			const uint8_t* element_ptr = dataAddress + i * byte_stride;
			for (int j = 0; j < num_comps; j++)
			{
				switch (acc->component_type)
				{
				case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:
				{
					const uint8_t* ptr = (const uint8_t*)element_ptr;
					out[i * num_comps + j] = (uint32_t)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_UNSIGNED_SHORT:
				{
					const uint16_t* ptr = (const uint16_t*)element_ptr;
					out[i * num_comps + j] = (uint32_t)ptr[j];
					break;
				}
				case TG3_COMPONENT_TYPE_UNSIGNED_INT:
				{
					const uint32_t* ptr = (const uint32_t*)element_ptr;
					out[i * num_comps + j] = ptr[j];
					break;
				}
				default:
					out[i * num_comps + j] = 0;
					break;
				}
			}
		}
	}

	void GLBAsset::_parseNodeTransformMatrix(const tg3_node* node, Mat4& mat)
	{
		Vec3 translation;
		translation.set(node->translation[0], node->translation[1], node->translation[2]);
		Vec3 scale;
		scale.set(node->scale[0], node->scale[1], node->scale[2]);
		Quat rotation;
		rotation.set(node->rotation[0], node->rotation[1], node->rotation[2], node->rotation[3]);
		mat.fromTRS(translation, rotation, scale);
	}
	const std::vector<FGlbNode>& GLBAsset::getNodes()
	{
		return this->_nodes;
	}
	const FGlbNodeTree& GLBAsset::getSceneTree()
	{
		return this->_sceneTree;
	}
	const std::vector<MeshAsset*>& GLBAsset::getMeshAssets()
	{
		return this->_meshAssets;
	}
	const std::vector<FAssetGlftMaterial*>& GLBAsset::getMaterialAssets()
	{
		return this->_materialAssets;
	}
	const std::vector<TextureAsset*>& GLBAsset::getTextureAssets()
	{
		return this->_textureAssets;
	}
	const std::vector<SkeletonAsset*>& GLBAsset::getSkeletonAssets()
	{
		return this->_skeletonAssets;
	}
	const std::vector<int32_t>& GLBAsset::getSkeletonRoots()
	{
		return this->_skeletonRoots;
	}
	const std::vector<AnimationAsset*>& GLBAsset::getAnimationAssets()
	{
		return this->_animationAssets;
	}
	void GLBAsset::destroy()
	{
	}
	GLBAsset::~GLBAsset()
	{
	}
}
