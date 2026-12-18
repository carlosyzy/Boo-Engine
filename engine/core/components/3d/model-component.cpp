// #include "model-component.h"
// #include "boo.h"
// #include "log.h"
// #include "core/scene/node-3d.h"
// #include "core/renderer/3d/mesh-renderer.h"
// #include "core/asset/glb-asset.h"
// #include "core/asset/mesh-asset.h"
// #include "core/asset/material-asset.h"
// #include "core/asset/texture-asset.h"

// namespace Boo
// {
//     ModelComponent::ModelComponent(std::string name, Node *node, std::string uuid)
//         : Component(name, node, uuid)
//     {
//         this->_layer = EComponentLayer::Layer3D;
//         this->_node3D = dynamic_cast<Node3D *>(node);
//     }
//     void ModelComponent::OnAwake()
//     {
//     }
//     void ModelComponent::OnEnable()
//     {
//     }
//     void ModelComponent::setGLBAsset(std::string glbAssetPath, std::string defaultMtlPath)
//     {
//         Asset *asset = assetManager->getAsset(glbAssetPath, true);
//         this->setGLBAsset(dynamic_cast<GLBAsset *>(asset), defaultMtlPath);
//     }
//     void ModelComponent::setGLBAsset(GLBAsset *glbAsset, std::string defaultMtlPath)
//     {
//         if (glbAsset == nullptr)
//         {
//             LOGI("[Boo:ModelComponent]::GLB asset is null");
//             return;
//         }
//         const FAssetModelNode &modelNode = glbAsset->getRoot();
//         const std::vector<MeshAsset *> &meshs = glbAsset->getMeshs();
//         const std::vector<TextureAsset *> &textures = glbAsset->getTextures();
//         const std::vector<FAssetGlftMaterial *> &materials = glbAsset->getMaterials();
//         this->_parseNode(this->_node3D, modelNode, defaultMtlPath, meshs, materials, textures);
//     }
//     void ModelComponent::_parseNode(Node3D *parent, const FAssetModelNode &modelNode,std::string defaultMtlPath, const std::vector<MeshAsset *> &meshs, const std::vector<FAssetGlftMaterial *> &materials, const std::vector<TextureAsset *> &textures)
//     {
//         if (parent == nullptr)
//         {
//             LOGE("[Boo:ModelComponent]::Cannot parse node: parent is null");
//             return;
//         }
//         if (modelNode.children.empty())
//         {
//             // 无子节点，直接返回
//             return;
//         }
//         for (const auto &child : modelNode.children)
//         {
//             Node3D *node3D = new Node3D(child.name);
//             parent->addChild(node3D);
//             node3D->setMatrix(child.local);
//             // std::cout<<"node3D name: "<<node3D->getName()<< "  x: " <<node3D->getPosition().getX()<< "  y: " <<node3D->getPosition().getY()<< "  z: " <<node3D->getPosition().getZ()<< "  scale: x " <<node3D->getScale().getX()<< "   y: " <<node3D->getScale().getY()<< "   z: " <<node3D->getScale().getZ() <<std::endl;
//             std::string meshUuid = child.meshUuid;
//             if (!meshUuid.empty())
//             {
//                 this->_parseMeshRenderer(node3D, child, defaultMtlPath, meshs, materials, textures);
//             }
//             this->_parseNode(node3D, child, defaultMtlPath, meshs, materials, textures);
//         }
//     }
//     void ModelComponent::_parseMeshRenderer(Node3D *node3D, const FAssetModelNode &modelNode,std::string defaultMtlPath, const std::vector<MeshAsset *> &meshs, const std::vector<FAssetGlftMaterial *> &materials, const std::vector<TextureAsset *> &textures)
//     {
//         if (node3D == nullptr || modelNode.meshUuid.empty())
//         {
//             LOGE("[Boo:ModelComponent]::Cannot parse mesh renderer: invalid node3D or mesh UUID");
//             return;
//         }
//         MeshRenderer *meshRenderer = dynamic_cast<MeshRenderer *>(node3D->addComponent("MeshRenderer"));
//         if (meshRenderer == nullptr)
//         {
//             LOGE("[Boo:ModelComponent]::Failed to create mesh renderer component");
//             return;
//         }
//         MeshAsset *mesh = this->_getMesh(modelNode.meshUuid, meshs);
//         if (mesh == nullptr)
//         {
//             LOGE("[Boo:ModelComponent]::Mesh not found (UUID: %s)", modelNode.meshUuid.c_str());
//             return;
//         }
//         meshRenderer->setMesh(mesh);
//         Asset *asset = assetManager->getAsset(defaultMtlPath, true);
//         if(asset == nullptr){
//             asset =  assetManager->getAsset(AssetBuiltinMaterial::Unlit, true);
//         }
//         MaterialAsset *defaultMtl = dynamic_cast<MaterialAsset *>(asset);
//         if (defaultMtl == nullptr)
//         {
//             LOGE("[Boo:ModelComponent]::Material not found (path: %s)", defaultMtlPath.c_str());
//             return;
//         }
//         for(size_t i = 0; i < modelNode.materialIndexs.size(); i++){
//             size_t index = modelNode.materialIndexs[i];
//             FAssetGlftMaterial *glMtlAsset = materials[index];
//             if (glMtlAsset != nullptr)
//             {
//                 meshRenderer->setMaterial(i, defaultMtl);
//                 MaterialAsset *_mlt=meshRenderer->getMaterial(i);
//                 if(_mlt != nullptr){
//                     _mlt->setRenderType(glMtlAsset->rendererType);
//                     _mlt->setTexture("baseTexture",this->_getTexture(glMtlAsset->baseTexture, textures));
//                     _mlt->setTexture("normalTexture",this->_getTexture(glMtlAsset->normalTexture, textures));
//                     _mlt->setTexture("metallicRoughnessTexture",this->_getTexture(glMtlAsset->metallicRoughnessTexture, textures));
//                     _mlt->setProperty("baseColor",glMtlAsset->baseColor[0],glMtlAsset->baseColor[1],glMtlAsset->baseColor[2],glMtlAsset->baseColor[3]);
//                     // _mlt->setProperty("alphaCull",glMtlAsset->alphaCull);
//                     // _mlt->setProperty("metallic",glMtlAsset->metallic);
//                     // _mlt->setProperty("roughness",glMtlAsset->roughness);
                    
//                 }
//             }
           
//         }
//     }
//     MeshAsset *ModelComponent::_getMesh(const std::string &meshPath, const std::vector<MeshAsset *> &meshs)
//     {
//         for (const auto &mesh : meshs)
//         {
//             if (mesh->getPath() == meshPath)
//             {
//                 return mesh;
//             }
//         }
//         return nullptr;
//     }
//     TextureAsset* ModelComponent::_getTexture(const std::string& texturePath, const std::vector<TextureAsset*>& textures)
//     {
//         for (const auto &texture : textures)
//         {
//             if (texture->getPath() == texturePath)
//             {
//                 return texture;
//             }
//         }
//         return nullptr;
//     }
//     void ModelComponent::OnDisable()
//     {
//     }
//     void ModelComponent::Update(float deltaTime)
//     {
//     }
//     void ModelComponent::LateUpdate(float deltaTime)
//     {
//     }
//     void ModelComponent::OnDestroy()
//     {
//     }

//     ModelComponent::~ModelComponent()
//     {
//     }
// } // namespace Boo

// // void ModelComponent::_parseGLTFAsset(GLBAsset *_gltfAsset)
// // {
// //     GLTFAsset *asset = dynamic_cast<GLTFAsset *>(assetManager->getAsset(gltfAssetPath,true));
// //     if (asset == nullptr)
// //     {
// //         LOGI("ModelComponent::setGLTFAsset, asset: %s not found", gltfAssetPath.c_str());
// //         return;
// //     }
// //     this->setGLTFAsset(asset);
// // }
// // void ModelComponent::setGLTFAsset(GLTFAsset *gltfAsset)
// // {
// //     if (this->_gltfAsset != nullptr && this->_gltfAsset->getUuid() == gltfAsset->getUuid())
// //     {
// //         LOGW("ModelComponent::setGLTFAsset, gltfAsset: %s already set", gltfAsset->getUuid().c_str());
// //         return;
// //     }
// //     this->_gltfAsset = gltfAsset;
// //     this->_parseGLTFAsset(gltfAsset);
// // }
// // void ModelComponent::_parseGLTFAsset(GLTFAsset *_gltfAsset)
// // {
// //     if (_gltfAsset == nullptr)
// //     {
// //         LOGE("ModelComponent::_parseGLTFAsset, gltfAsset: nullptr");
// //         return;
// //     }
// //     // const GLTFNode &root = this->_gltfAsset->getRoot();
// //     // this->_parseGLTFNode(this->_node3D, this->_gltfAsset->getRoot());
// // }
// // void ModelComponent::_parseGLTFNode(Node3D *parent, const GLTFNode &gltfNode)
// // {
// //     if (parent == nullptr)
// //     {
// //         LOGE("ModelComponent::_parseGLTFNode, parent: nullptr");
// //         return;
// //     }
// //     if (gltfNode.children.empty())
// //     {
// //         // 无子节点，直接返回
// //         return;
// //     }
// //     for (const auto &child : gltfNode.children)
// //     {
// //         Node3D *node3D = new Node3D(child.name);
// //         parent->addChild(node3D);
// //         node3D->setMatrix(child.local);
// //         std::string meshUuid = child.meshUuid;
// //         if (!meshUuid.empty())
// //         {
// //             this->_parseGLTFMeshRenderer(node3D, meshUuid);
// //         }
// //         this->_parseGLTFNode(node3D, child);
// //     }
// // }
// // void ModelComponent::_parseGLTFMeshRenderer(Node3D *node3D, const std::string &meshUuid)
// // {
// //     if (node3D == nullptr)
// //     {
// //         LOGE("ModelComponent::_parseGLTFMeshRenderer, node3D: nullptr");
// //         return;
// //     }
// //     if (meshUuid.empty())
// //     {
// //         LOGE("ModelComponent::_parseGLTFMeshRenderer, meshUuid: empty");
// //         return;
// //     }
// //     MeshRenderer *meshRenderer = dynamic_cast<MeshRenderer *>(node3D->addComponent("MeshRenderer"));
// //     if (meshRenderer == nullptr)
// //     {
// //         LOGE("ModelComponent::_parseGLTFMeshRenderer, meshRenderer: nullptr");
// //         return;
// //     }

// //     MeshAsset *meshAsset = dynamic_cast<MeshAsset *>(assetManager->getAsset(meshUuid,true));
// //     if (meshAsset == nullptr)
// //     {
// //         LOGE("ModelComponent::_parseGLTFMeshRenderer, meshAsset: nullptr");
// //         return;
// //     }
// //     meshRenderer->setMesh(meshAsset);
// // }
// // void ModelComponent::setMaterial(std::string meshNodePath, int meshIndex, std::string materialPath)
// // {
// //     MaterialAsset *material = dynamic_cast<MaterialAsset *>(assetManager->getAsset(materialPath,true));
// //     if (material == nullptr)
// //     {
// //         LOGE("ModelComponent::setMaterial, material: %s not found", materialPath.c_str());
// //         return;
// //     }
// //     this->setMaterial(meshNodePath, meshIndex, material);
// // }
// // void ModelComponent::setMaterial(std::string meshNodePath, int meshIndex, MaterialAsset *material)
// // {
// //     MeshRenderer *meshRenderer = this->_getMeshRenderer(meshNodePath);
// //     if (meshRenderer == nullptr)
// //         return;
// //     meshRenderer->setMaterial(meshIndex, material);
// // }
// // MeshRenderer *ModelComponent::_getMeshRenderer(const std::string &meshNodePath)
// // {
// //     if (this->_node3D == nullptr)
// //     {
// //         LOGE("ModelComponent::_getMeshRenderer, _node3D: nullptr");
// //         return nullptr;
// //     }
// //     Node *current = this->_node3D;
// //     std::stringstream ss(meshNodePath);
// //     std::string segment;
// //     while (std::getline(ss, segment, '/'))
// //     {
// //         if (segment.empty())
// //             continue;
// //         current = current->getChildByName(segment);
// //         if (current == nullptr)
// //         {
// //             LOGE("ModelComponent::_getMeshRenderer, node: %s not found in path: %s", segment.c_str(), meshNodePath.c_str());
// //             return nullptr;
// //         }
// //     }
// //     MeshRenderer *meshRenderer = dynamic_cast<MeshRenderer *>(current->getComponent("MeshRenderer"));
// //     if (meshRenderer == nullptr)
// //     {
// //         LOGE("ModelComponent::_getMeshRenderer, MeshRenderer not found on node: %s", meshNodePath.c_str());
// //     }
// //     return meshRenderer;
// // }
// // // --- setTexture ---
// // void ModelComponent::setTexture(std::string meshNodePath, std::string texturePath)
// // {
// //     this->setTexture(meshNodePath, 0, texturePath);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, TextureAsset *texture)
// // {
// //     this->setTexture(meshNodePath, 0, texture);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, std::string key, std::string texturePath)
// // {
// //     this->setTexture(meshNodePath, 0, key, texturePath);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, std::string key, TextureAsset *texture)
// // {
// //     this->setTexture(meshNodePath, 0, key, texture);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, int mtlIndex, std::string texturePath)
// // {
// //     TextureAsset *texture = dynamic_cast<TextureAsset *>(assetManager->getAsset(texturePath,true));
// //     if (texture == nullptr)
// //     {
// //         LOGE("ModelComponent::setTexture, texture: %s not found", texturePath.c_str());
// //         return;
// //     }
// //     this->setTexture(meshNodePath, mtlIndex, texture);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, int mtlIndex, TextureAsset *texture)
// // {
// //     MeshRenderer *meshRenderer = this->_getMeshRenderer(meshNodePath);
// //     if (meshRenderer == nullptr)
// //         return;
// //     std::vector<MaterialAsset *> materials = meshRenderer->getMaterials();
// //     if (mtlIndex < 0 || mtlIndex >= (int)materials.size())
// //     {
// //         LOGE("ModelComponent::setTexture, mtlIndex: %d out of range", mtlIndex);
// //         return;
// //     }
// //     materials[mtlIndex]->setTexture(texture);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, int mtlIndex, std::string key, std::string texturePath)
// // {
// //     TextureAsset *texture = dynamic_cast<TextureAsset *>(assetManager->getAsset(texturePath,true));
// //     if (texture == nullptr)
// //     {
// //         LOGE("ModelComponent::setTexture, texture: %s not found", texturePath.c_str());
// //         return;
// //     }
// //     this->setTexture(meshNodePath, mtlIndex, key, texture);
// // }
// // void ModelComponent::setTexture(std::string meshNodePath, int mtlIndex, std::string key, TextureAsset *texture)
// // {
// //     MeshRenderer *meshRenderer = this->_getMeshRenderer(meshNodePath);
// //     if (meshRenderer == nullptr)
// //         return;
// //     std::vector<MaterialAsset *> materials = meshRenderer->getMaterials();
// //     if (mtlIndex < 0 || mtlIndex >= (int)materials.size())
// //     {
// //         LOGE("ModelComponent::setTexture, mtlIndex: %d out of range", mtlIndex);
// //         return;
// //     }
// //     materials[mtlIndex]->setTexture(key, texture);
// // }