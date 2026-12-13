// #pragma once
// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
// #include <sstream>
// #include <iomanip>
// #include <cstdint>
// #include <array>
// #include "core/renderer/renderer.h"
// #include "core/component/component-register.h"
// namespace Boo
// {
//     class Node;
//     class Node3D;
//     class MaterialAsset;
//     class TextureAsset;
//     class MeshAsset;
//     class SkyComponent : public Renderer
//     {
//     protected:
//         Node3D *_node3D;
//         MeshAsset* _cubeMapMesh;
//         MaterialAsset* _cubeMapMtl;
//         bool _canRenderer(Camera* camera) override;
//         void _setTexture(std::string key, TextureAsset* textureAsset);
//     public:
//         SkyComponent(std::string name, Node *node, std::string uuid = "");
//         void OnAwake() override;
//         void OnEnable() override;
//         void setTextureTop(std::string texturePath);
//         void setTextureTop(TextureAsset* textureAsset);
//         void setTextureBottom(std::string texturePath);
//         void setTextureBottom(TextureAsset* textureAsset);
//         void setTextureLeft(std::string texturePath);
//         void setTextureLeft(TextureAsset* textureAsset);
//         void setTextureRight(std::string texturePath);
//         void setTextureRight(TextureAsset* textureAsset);
//         void setTextureFront(std::string texturePath);
//         void setTextureFront(TextureAsset* textureAsset);
//         void setTextureBack(std::string texturePath);
//         void setTextureBack(TextureAsset* textureAsset);
//         void Update(float deltaTime) override;
//         void LateUpdate(float deltaTime) override;
//         void Render(Camera* camera);
//         void OnDisable() override;
//         void OnDestroy() override {};
//         void destroy() override;
//         ~SkyComponent();
//     };
//     REGISTER_COMPONENT(SkyComponent, "Sky Renderer Component")
// }