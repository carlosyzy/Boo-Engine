// #pragma once
// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
// #include <sstream>
// #include <iomanip>
// #include <cstdint>
// #include <array>
// #include <cstdint>
// #include "core/component/component.h"
// #include "core/component/component-register.h"

// namespace Boo
// {
//     class Node;
//     class MaterialAsset;
//     class TextureAsset;
//     class Node3D;
//     class MeshAsset;
//     class MeshRenderer;
//     class GLBAsset;
//     struct FAssetModelNode;
//     struct FAssetGlftMaterial;

//     class ModelComponent : public Component
//     {
//     private:
//         Node3D *_node3D;
//         void _parseNode(Node3D *parent, const FAssetModelNode &modelNode,std::string defaultMtlPath, const std::vector<MeshAsset *> &meshs, const std::vector<FAssetGlftMaterial *> &materials, const std::vector<TextureAsset *> &textures);
//         void _parseMeshRenderer(Node3D *node3D, const FAssetModelNode &modelNode,std::string defaultMtlPath, const std::vector<MeshAsset *> &meshs, const std::vector<FAssetGlftMaterial *> &materials, const std::vector<TextureAsset *> &textures);
//         MeshAsset *_getMesh(const std::string &meshUuid, const std::vector<MeshAsset *> &meshs);
//         TextureAsset* _getTexture(const std::string& texturePath, const std::vector<TextureAsset*>& textures);

//     public:
//         ModelComponent(std::string name, Node *node, std::string uuid = "");
//         void OnAwake() override;
//         void OnEnable() override;
//         /**
//          * @brief 设置GLB资产
//          * @param glbAssetPath GLB资产路径
//          * @param mtlPath 材质资产路径 默认使用的材质资产路径
//          */
//         void setGLBAsset(std::string glbAssetPath, std::string mtlPath);
//         void setGLBAsset(GLBAsset *glbAsset, std::string mtlPath);

//         void Update(float deltaTime) override;
//         void LateUpdate(float deltaTime) override;
//         void OnDisable() override;
//         void OnDestroy() override;

//         ~ModelComponent() override;
//     };
//     REGISTER_COMPONENT(ModelComponent, "Model Component");
// } // namespace Boo