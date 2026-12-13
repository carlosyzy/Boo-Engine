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
static const uint64_t FUZZ_MEMORY_BUDGET = 64ULL * 1024 * 1024;
namespace Boo
{
    GLBAsset::GLBAsset(AssetManager *manager) : Asset(manager),
                           _meshMap({}),
                           _textureMap({}),
                           _materialMap({})
    {
        this->_type = EAssetType::GLB;
    }
    GLBAsset::GLBAsset(AssetManager *manager, std::string path, std::string name) : Asset(manager, path, name),
                                                             _meshMap({}),
                                                             _textureMap({}),
                                                             _materialMap({})
    {
        this->_type = EAssetType::GLB;
    }
    // void GLBAsset::create(const std::vector<uint8_t> &bytes)
    // {
    //     long long parseStart = TimeUtil::nowTime();
    //     tg3_parse_options opts;
    //     opts.preserve_image_channels = 1;
    //     opts.images_as_is = 0;
    //     tg3_error_stack errors;
    //     tg3_model model;
    //     tg3_parse_options_init(&opts);
    //     tg3_error_stack_init(&errors);

    //     tg3_error_code err = tg3_parse_glb(&model, &errors, bytes.data(), (uint64_t)bytes.size(), "", 0, &opts);
    //     if (err != TG3_OK)
    //     {
    //         for (uint32_t i = 0; i < errors.count; i++)
    //         {
    //             const auto &entry = errors.entries[i];
    //             const char *message = entry.message ? entry.message : "No parser details";
    //             if (entry.severity == TG3_SEVERITY_ERROR)
    //                 LOGE("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
    //             else if (entry.severity == TG3_SEVERITY_WARNING)
    //                 LOGW("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
    //             else
    //                 LOGI("[Boo:GLBAsset]::%s: %s", _path.c_str(), message);
    //         }
    //     }
    //     this->_parseTextures(&model);
    //     this->_parseMaterials(&model);
    //     this->_parseMeshes(&model);
    //     this->_parseScenes(&model);

    //     tg3_model_free(&model);
    //     tg3_error_stack_free(&errors);
    //     long long parseEnd = TimeUtil::nowTime();
    //     long long parseDuration = parseEnd - parseStart;
    //     LOGI("[Boo:GLBAsset]::Parse duration: %lld ms", parseDuration);
    // }
    // void GLBAsset::_parseTextures(const tg3_model *model)
    // {
    //     uint32_t textureCount = model->textures_count;
    //     this->_textureMap.resize(textureCount);
    //     for (uint32_t i = 0; i < textureCount; i++)
    //     {
    //         const tg3_texture *texture = &model->textures[i];
    //         // 获取源图像索引
    //         int32_t image_idx = texture->source;
    //         int32_t sampler_idx = texture->sampler;
    //         if (image_idx >= 0)
    //         {
    //             const tg3_image *image = &model->images[image_idx];
    //             uint32_t bufferViewIndex = image->buffer_view;
    //             if (bufferViewIndex >= 0)
    //             {
    //                 const tg3_buffer_view *bufferView = &model->buffer_views[bufferViewIndex];
    //                 const tg3_buffer *buffer = &model->buffers[bufferView->buffer];
    //                 const uint8_t *imageData = buffer->data.data + bufferView->byte_offset;
    //                 size_t imageSize = bufferView->byte_length;
    //                 std::string textureName = image->name.data;
    //                 std::string texturePath = "private::" + (std::filesystem::path(this->_path).parent_path() / (this->_name + ":" + textureName)).string();
    //                 TextureAsset *textureAsset = new TextureAsset(this->_manager, texturePath, textureName);
    //                 textureAsset->create(imageData, imageSize);
    //                 this->_textureMap[i] = textureAsset;
    //             }
    //         }
    //     }
    // }
    // void GLBAsset::_parseMaterials(const tg3_model *model)
    // {
    //     uint32_t materialCount = model->materials_count;
    //     this->_materialMap.resize(materialCount);
    //     for (uint32_t i = 0; i < materialCount; i++)
    //     {
    //         FAssetGlftMaterial *assetMaterial = new FAssetGlftMaterial();
    //         const tg3_material *material = &model->materials[i];
    //         std::string materialName(material->name.data, material->name.len);
    //         assetMaterial->name = materialName;
    //         // 解析透明材质
    //         if (material->alpha_mode.data)
    //         {
    //             if (tg3_str_equals_cstr(material->alpha_mode, "BLEND"))
    //             {
    //                 assetMaterial->rendererType = ERendererType::Transparent;
    //             }
    //             else
    //             {
    //                 assetMaterial->rendererType = ERendererType::Opaque;
    //             }
    //         }
    //         // 解析双面材质
    //         if (material->double_sided == 1)
    //         {
    //             assetMaterial->cullMode = ERendererCullMode::None;
    //         }
    //         else
    //         {
    //             assetMaterial->cullMode = ERendererCullMode::Back;
    //         }
    //         // alphaCut
    //         assetMaterial->alphaCull = material->alpha_cutoff;
    //         const tg3_pbr_metallic_roughness *pbrMetallicRoughness = &material->pbr_metallic_roughness;
    //         // 解析基础颜色
    //         assetMaterial->baseColor[0] = pbrMetallicRoughness->base_color_factor[0];
    //         assetMaterial->baseColor[1] = pbrMetallicRoughness->base_color_factor[1];
    //         assetMaterial->baseColor[2] = pbrMetallicRoughness->base_color_factor[2];
    //         assetMaterial->baseColor[3] = pbrMetallicRoughness->base_color_factor[3];
    //         // 基础纹理
    //         const tg3_texture_info *baseColorTexture = &pbrMetallicRoughness->base_color_texture;
    //         if (baseColorTexture->index >= 0)
    //         {
    //             TextureAsset *textureAsset = this->_textureMap[baseColorTexture->index];
    //             assetMaterial->baseTexture = textureAsset == nullptr ? "" : textureAsset->getPath();

    //         }
    //         // 解析金属度
    //         assetMaterial->metallic = pbrMetallicRoughness->metallic_factor;
    //         // 解析粗糙度
    //         assetMaterial->roughness = pbrMetallicRoughness->roughness_factor;
    //         // 金属粗糙度纹理
    //         const tg3_texture_info *roughnessTexture = &pbrMetallicRoughness->metallic_roughness_texture;
    //         if (roughnessTexture->index >= 0)
    //         {
    //             TextureAsset *textureAsset = this->_textureMap[roughnessTexture->index];
    //             assetMaterial->metallicRoughnessTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
    //         }
    //         // 法线纹理
    //         const tg3_normal_texture_info *normalTexture = &material->normal_texture;
    //         assetMaterial->normalScale = normalTexture->scale;
    //         if (normalTexture->index >= 0)
    //         {
    //             TextureAsset *textureAsset = this->_textureMap[normalTexture->index];
    //             assetMaterial->normalTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
    //         }
    //         // 遮挡纹理
    //         const tg3_occlusion_texture_info *occlusionTexture = &material->occlusion_texture;
    //         assetMaterial->occlusionStrength = occlusionTexture->strength;
    //         if (occlusionTexture->index >= 0)
    //         {
    //             TextureAsset *textureAsset = this->_textureMap[occlusionTexture->index];
    //             assetMaterial->occlusionTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
    //         }
    //         // 自发光
    //         //  解析自发光因子
    //         assetMaterial->emissionFactor[0] = material->emissive_factor[0];
    //         assetMaterial->emissionFactor[1] = material->emissive_factor[1];
    //         assetMaterial->emissionFactor[2] = material->emissive_factor[2];
    //         // 发光纹理
    //         const tg3_texture_info *emissionTexture = &material->emissive_texture;
    //         if (emissionTexture->index >= 0)
    //         {
    //             TextureAsset *textureAsset = this->_textureMap[emissionTexture->index];
    //             assetMaterial->emissionTexture = textureAsset == nullptr ? "" : textureAsset->getPath();
    //         }
    //         this->_materialMap[i] = assetMaterial;
    //     }
    // }
    // void GLBAsset::_parseMeshes(const tg3_model *model)
    // {
    //     uint32_t meshCount = model->meshes_count;
    //     this->_meshMap.resize(meshCount);
    //     for (uint32_t mesh_idx = 0; mesh_idx < meshCount; mesh_idx++)
    //     {
    //         const tg3_mesh *mesh = &model->meshes[mesh_idx];
    //         std::string meshName(mesh->name.data, mesh->name.len);
    //         // 解析基元
    //         uint32_t primitives_count = mesh->primitives_count;
    //         std::vector<FMeshPrimitive> primitives;
    //         primitives.resize(primitives_count);
    //         // 遍历网格中的每个基元
    //         for (uint32_t prim_idx = 0; prim_idx < primitives_count; prim_idx++)
    //         {
    //             FMeshPrimitive primitive;
    //             primitive.index = prim_idx;
    //             primitive.mode = EMeshMode::Model;
    //             const tg3_primitive *prim = &mesh->primitives[prim_idx];
    //             this->_parsePrimitive(model, prim, primitive);
    //             primitives[prim_idx] = primitive;
    //             // std::cout << "prim_idx: " << prim_idx << std::endl;
    //             // std::cout << "prim->positions_count: " << primitive._positions.size() << std::endl;
    //             // std::cout << "prim->normals_count: " << primitive._normals.size() << std::endl;
    //             // std::cout << "prim->uvs_count: " << primitive._uvs.size() << std::endl;
    //             // std::cout << "prim->uvs1_count: " << primitive._uvs1.size() << std::endl;
    //             // std::cout << "prim->uvs2_count: " << primitive._uvs2.size() << std::endl;
    //             // std::cout << "prim->colors_count: " << primitive._colors.size() << std::endl;
    //             // std::cout << "prim->tangents_count: " << primitive._tangents.size() << std::endl;
    //             // std::cout << "prim->indices_count: " << primitive._indices.size() << std::endl;
    //         }
    //         std::string meshPath = "private::" + (std::filesystem::path(this->_path).parent_path() / (this->_name + ":" + meshName)).string();
    //         MeshAsset *meshAsset = new MeshAsset(this->_manager, meshPath, meshName);
    //         meshAsset->create(primitives);
    //         this->_meshMap[mesh_idx] = meshAsset;
    //     }
    // }
    // void GLBAsset::_parsePrimitive(const tg3_model *model, const tg3_primitive *prim, FMeshPrimitive &primitiveData)
    // {
    //     const uint32_t attributes_count = prim->attributes_count;
    //     for (uint32_t attribute_index = 0; attribute_index < attributes_count; attribute_index++)
    //     {
    //         const tg3_str_int_pair *attribute = &prim->attributes[attribute_index];
    //         std::string key(attribute->key.data, attribute->key.len);
    //         int accessorIndex = attribute->value;
    //         // 解析accessor(存储位置)
    //         const tg3_accessor *acc = &model->accessors[accessorIndex];
    //         if (key == "POSITION")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._positions);
    //         }
    //         else if (key == "NORMAL")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._normals);
    //         }
    //         else if (key == "TEXCOORD_0")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._uvs);
    //         }
    //         else if (key == "TEXCOORD_1")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._uvs1);
    //         }
    //         else if (key == "TEXCOORD_2")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._uvs2);
    //         }
    //         else if (key == "TANGENT")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._tangents);
    //         }
    //         else if (key == "COLOR_0")
    //         {
    //             this->readAccessorAsFloats(model, acc, primitiveData._colors);
    //         }
    //     }
    //     // 填充缺失的属性数据
    //     uint64_t positionCount = primitiveData._positions.size() / 3;
    //     if (primitiveData._normals.empty())
    //     {
    //         primitiveData._normals.resize(positionCount * 3, 0.0f);
    //     }
    //     if (primitiveData._uvs.empty())
    //     {
    //         primitiveData._uvs.resize(positionCount * 2, 0.0f);
    //     }
    //     if (primitiveData._uvs1.empty())
    //     {
    //         primitiveData._uvs1.resize(positionCount * 2, 0.0f);
    //     }
    //     if (primitiveData._uvs2.empty())
    //     {
    //         primitiveData._uvs2.resize(positionCount * 2, 0.0f);
    //     }
    //     if (primitiveData._colors.empty())
    //     {
    //         primitiveData._colors.resize(positionCount * 4, 0.0f);
    //     }
    //     if (primitiveData._tangents.empty())
    //     {
    //         primitiveData._tangents.resize(positionCount * 4, 0.0f);
    //     }
    //     // 填充索引数据
    //     uint32_t indicesIndex = prim->indices;
    //     if (indicesIndex >= 0)
    //     {
    //         const tg3_accessor *indices_acc = &model->accessors[indicesIndex];
    //         this->readAccessorAsUint32(model, indices_acc, primitiveData._indices);
    //     }
    //     else
    //     {
    //         LOGW("[Boo:GLBAsset]::Primitive indices empty, using position indices instead");
    //         primitiveData._indices.resize(positionCount);
    //         for (uint64_t i = 0; i < positionCount; i++)
    //         {
    //             primitiveData._indices[i] = (uint32_t)i;
    //         }
    //     }
    // }
    // void GLBAsset::readAccessorAsFloats(const tg3_model *model, const tg3_accessor *acc, std::vector<float> &out)
    // {
    //     // 解析buffer_view(缓冲区视图)
    //     const tg3_buffer_view *bufferView = &model->buffer_views[acc->buffer_view];
    //     // 解析buffer(缓冲区)
    //     const tg3_buffer *buffer = &model->buffers[bufferView->buffer];
    //     const uint8_t *dataAddress = (const uint8_t *)(buffer->data.data + bufferView->byte_offset + acc->byte_offset);
    //     int32_t comp_size = tg3_component_size(acc->component_type);
    //     int32_t num_comps = tg3_num_components(acc->type);
    //     int32_t byte_stride = tg3_accessor_byte_stride(acc, bufferView);
    //     if (comp_size < 0 || num_comps < 0 || byte_stride < 0)
    //     {
    //         LOGW("[Boo:GLBAsset]::Invalid accessor parameters");
    //         return;
    //     }
    //     // 存储数量
    //     const uint64_t count = acc->count;
    //     uint64_t total_size = count * num_comps;
    //     out.resize(total_size);
    //     // 解析数据
    //     for (uint64_t i = 0; i < count; i++)
    //     {
    //         const uint8_t *element_ptr = dataAddress + i * byte_stride;
    //         for (int j = 0; j < num_comps; j++)
    //         {
    //             switch (acc->component_type)
    //             {
    //             case TG3_COMPONENT_TYPE_BYTE:
    //             {
    //                 const int8_t *ptr = (const int8_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:
    //             {
    //                 const uint8_t *ptr = (const uint8_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j] / 255.0f;
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_SHORT:
    //             {
    //                 const int16_t *ptr = (const int16_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_UNSIGNED_SHORT:
    //             {
    //                 const uint16_t *ptr = (const uint16_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_INT:
    //             {
    //                 const int32_t *ptr = (const int32_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_UNSIGNED_INT:
    //             {
    //                 const uint32_t *ptr = (const uint32_t *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_FLOAT:
    //             {
    //                 const float *ptr = (const float *)element_ptr;
    //                 out[i * num_comps + j] = ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_DOUBLE:
    //             {
    //                 const double *ptr = (const double *)element_ptr;
    //                 out[i * num_comps + j] = (float)ptr[j];
    //                 break;
    //             }
    //             default:
    //                 out[i * num_comps + j] = 0.0f;
    //                 break;
    //             }
    //         }
    //     }
    // }

    // void GLBAsset::readAccessorAsUint32(const tg3_model *model, const tg3_accessor *acc, std::vector<uint32_t> &out)
    // {
    //     // 解析buffer_view(缓冲区视图)
    //     const tg3_buffer_view *bufferView = &model->buffer_views[acc->buffer_view];
    //     // 解析buffer(缓冲区)
    //     const tg3_buffer *buffer = &model->buffers[bufferView->buffer];
    //     const uint8_t *dataAddress = (const uint8_t *)(buffer->data.data + bufferView->byte_offset + acc->byte_offset);
    //     int32_t comp_size = tg3_component_size(acc->component_type);
    //     int32_t num_comps = tg3_num_components(acc->type);
    //     int32_t byte_stride = tg3_accessor_byte_stride(acc, bufferView);
    //     if (comp_size < 0 || num_comps < 0 || byte_stride < 0)
    //     {
    //         LOGW("[Boo:GLBAsset]::Invalid accessor parameters");
    //         return;
    //     }
    //     // 存储数量
    //     const uint64_t count = acc->count;
    //     uint64_t total_size = count * num_comps;
    //     out.resize(total_size);
    //     // 解析数据
    //     for (uint64_t i = 0; i < count; i++)
    //     {
    //         const uint8_t *element_ptr = dataAddress + i * byte_stride;
    //         for (int j = 0; j < num_comps; j++)
    //         {
    //             switch (acc->component_type)
    //             {
    //             case TG3_COMPONENT_TYPE_UNSIGNED_BYTE:
    //             {
    //                 const uint8_t *ptr = (const uint8_t *)element_ptr;
    //                 out[i * num_comps + j] = (uint32_t)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_UNSIGNED_SHORT:
    //             {
    //                 const uint16_t *ptr = (const uint16_t *)element_ptr;
    //                 out[i * num_comps + j] = (uint32_t)ptr[j];
    //                 break;
    //             }
    //             case TG3_COMPONENT_TYPE_UNSIGNED_INT:
    //             {
    //                 const uint32_t *ptr = (const uint32_t *)element_ptr;
    //                 out[i * num_comps + j] = ptr[j];
    //                 break;
    //             }
    //             default:
    //                 out[i * num_comps + j] = 0;
    //                 break;
    //             }
    //         }
    //     }
    // }

    // void GLBAsset::_parseScenes(const tg3_model *model)
    // {
    //     this->_root = {};
    //     this->_root.name = this->_name.empty() ? "gltf_root" : this->_name;
    //     this->_root.local = Mat4::identity();
    //     this->_root.meshUuid = "";
    //     this->_root.path = this->_name;
    //     // 解析场景
    //     const tg3_scene *scene = &model->scenes[0];
    //     // 遍历场景中的所有根节点
    //     for (uint32_t i = 0; i < scene->nodes_count; i++)
    //     {
    //         int32_t nodeIdx = scene->nodes[i];
    //         if (nodeIdx >= 0 && nodeIdx < (int32_t)model->nodes_count)
    //         {
    //             this->_parseNode(this->_root, model, nodeIdx);
    //         }
    //     }
    // }
    // void GLBAsset::_parseNode(FAssetModelNode &parent, const tg3_model *model, int32_t nodeIdx)
    // {
    //     if (nodeIdx < 0 || nodeIdx >= (int32_t)model->nodes_count)
    //     {
    //         return;
    //     }
    //     const tg3_node *node = &model->nodes[nodeIdx];
    //     FAssetModelNode nodeData = {};
    //     nodeData.name = std::string(node->name.data, node->name.len);
    //     nodeData.path = parent.path + "/" + nodeData.name;
    //     this->_parseNodeTransformMatrix(node, nodeData.local);
    //     // LOGI("GLBAsset:: create node name: %s, path: %s", nodeData.name.c_str(), nodeData.path.c_str());
    //     nodeData.meshUuid = "";
    //     nodeData.materialIndexs.clear();
    //     if (node->mesh >= 0)
    //     {
    //         uint32_t meshIndex = (uint32_t)node->mesh;
    //         if (meshIndex < (int32_t)this->_meshMap.size() && this->_meshMap[meshIndex] != nullptr)
    //         {
    //             nodeData.meshUuid = this->_meshMap[meshIndex]->getPath();
    //             const tg3_mesh *mesh = &model->meshes[meshIndex];
    //             nodeData.materialIndexs.resize(mesh->primitives_count, -1);
    //             for (uint32_t i = 0; i < mesh->primitives_count; i++)
    //             {
    //                 const tg3_primitive *prim = &mesh->primitives[i];
    //                 uint32_t materialIndex = prim->material;
    //                 nodeData.materialIndexs[i] = materialIndex;
    //             }
    //         }
    //     }
    //     // 递归解析子节点
    //     for (uint32_t i = 0; i < node->children_count; i++)
    //     {
    //         int32_t childIdx = node->children[i];
    //         if (childIdx >= 0 && childIdx < (int32_t)model->nodes_count)
    //         {
    //             this->_parseNode(nodeData, model, childIdx);
    //         }
    //     }
    //     // 添加到父节点的子节点列表
    //     parent.children.push_back(nodeData);
    // }
    // void GLBAsset::_parseNodeTransformMatrix(const tg3_node *node, Mat4 &mat)
    // {
    //     Vec3 translation;
    //     translation.set(node->translation[0], node->translation[1], node->translation[2]);
    //     Vec3 scale;
    //     scale.set(node->scale[0], node->scale[1], node->scale[2]);
    //     Quat rotation;
    //     rotation.set(node->rotation[0], node->rotation[1], node->rotation[2], node->rotation[3]);
    //     mat.fromTRS(translation, rotation, scale);
    // }
    // const FAssetModelNode &GLBAsset::getRoot()
    // {
    //     return this->_root;
    // }
    // const std::vector<MeshAsset *> &GLBAsset::getMeshs()
    // {
    //     return this->_meshMap;
    // }
    // const std::vector<FAssetGlftMaterial *> &GLBAsset::getMaterials()
    // {
    //     return this->_materialMap;
    // }
    // const std::vector<TextureAsset *> &GLBAsset::getTextures()
    // {
    //     return this->_textureMap;
    // }
    void GLBAsset::destroy()
    {
    }
    GLBAsset::~GLBAsset()
    {
    }
}
