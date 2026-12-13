// #include "sky-component.h"
// #include "boo.h"
// #include "log.h"
// #include "core/scene/node-3d.h"
// #include "core/renderer/3d/mesh-renderer.h"
// #include "core/renderer/camera.h"
// #include "core/asset/glb-asset.h"
// #include "core/asset/mesh-asset.h"
// #include "core/asset/material-asset.h"
// #include "core/asset/texture-asset.h"
// #include "core/gfx/gfx-manager.h"
// namespace Boo
// {
//     SkyComponent::SkyComponent(std::string name, Node *node, std::string uuid)
//         : Renderer(name, node, uuid)
//     {
//         this->_layer = EComponentLayer::Layer3D;
//         this->_node3D = dynamic_cast<Node3D *>(node);
//         this->_cubeMapMesh = nullptr;
//         this->_cubeMapMtl = nullptr;
//     }
//     void SkyComponent::OnAwake()
//     {
//         Renderer::OnAwake();
//         FMeshPrimitive primitive{};
//         primitive.index = 0;
//         primitive.mode = EMeshMode::Model;
//         std::vector<float> _positions = {
//             -1.0f, -1.0f, 1.0f,  // 0: ǰ����
//             1.0f, -1.0f, 1.0f,  // 1: ǰ����
//             1.0f, 1.0f, 1.0f,  // 2: ǰ����
//             -1.0f, 1.0f, 1.0f,  // 3: ǰ����
//             -1.0f, -1.0f, -1.0f,  // 4: ������
//             1.0f, -1.0f, -1.0f,  // 5: ������
//             1.0f, 1.0f, -1.0f,  // 6: ������
//             -1.0f, 1.0f, -1.0f  // 7: ������
//         };
//         std::vector<uint32_t> _indices = {
//             // ǰ��
//            0, 1, 2,  2, 3, 0,
//            // ����
//            5, 4, 7,  5, 7, 6,
//            // ����
//            4, 0, 3,  3, 7, 4,
//            // ����
//            1, 5, 6,  6, 2, 1,
//            // ����
//            3, 2, 6,  6, 7, 3,
//            // ����
//            4, 5, 1,  1, 0, 4,
//         };
//         primitive._positions = _positions;
//         primitive._indices = _indices;
//         size_t count = _positions.size() / 3;
//         primitive._normals.resize(count * 3, 0);
//         primitive._uvs.resize(count * 2, 0);
//         primitive._uvs1.resize(count * 2, 0);
//         primitive._uvs2.resize(count * 2, 0);
//         primitive._colors.resize(count*4, 0);
//         primitive._tangents.resize(count * 4, 0);
//         this->_cubeMapMesh = new MeshAsset();
//         this->_cubeMapMesh->create({ primitive });
//         Asset* asset = assetManager->getAsset("internal/shaders/sky/sky.mtl",true);
//         if (asset != nullptr&& dynamic_cast<MaterialAsset*>(asset) !=nullptr) {
//             this->_cubeMapMtl = new MaterialAsset();
//             this->_cubeMapMtl->create(dynamic_cast<MaterialAsset*>(asset));
//             std::cout << "aaaa create sky mtl" << std::endl;
//         }
//     }
//     void SkyComponent::OnEnable()
//     {
//         Renderer::OnEnable();
//     }
//     void  SkyComponent::_setTexture(std::string key, TextureAsset* textureAsset) {
//         if (key.empty() || textureAsset == nullptr||this->_cubeMapMtl==nullptr) {
//             return;
//         }
//         this->_cubeMapMtl->setTexture(key, textureAsset);
//     }
//     void SkyComponent::setTextureTop(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureTop(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureTop(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("topTexture", textureAsset);
//     }
//     void SkyComponent::setTextureBottom(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureBottom(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureBottom(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("bottomTexture", textureAsset);
//     }
//     void SkyComponent::setTextureLeft(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureLeft(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureLeft(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("leftTexture", textureAsset);
//     }
//     void SkyComponent::setTextureRight(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureRight(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureRight(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("rightTexture", textureAsset);
//     }
//     void SkyComponent::setTextureFront(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureFront(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureFront(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("frontTexture", textureAsset);
//     }
//     void SkyComponent::setTextureBack(std::string texturePath) {
//         if (texturePath.empty()) return;
//         Asset* asset = assetManager->getAsset(texturePath, true);
//         this->setTextureBack(dynamic_cast<TextureAsset*>(asset));
//     }
//     void SkyComponent::setTextureBack(TextureAsset* textureAsset) {
//         if (textureAsset == nullptr) {
//             return;
//         }
//         this->_setTexture("backTexture", textureAsset);
//     }
//     void SkyComponent::Update(float deltaTime)
//     {
//         Renderer::Update(deltaTime);
//     }
//     void SkyComponent::LateUpdate(float deltaTime)
//     {
//         Renderer::LateUpdate(deltaTime);
//     }
//     bool SkyComponent::_canRenderer(Camera* camera) {
//         if (!Renderer::_canRenderer(camera)) {
//             return false;
//         }
//         return true;
//     }
//     /**
//      * @brief �����Ⱦ����
//      * ��ǰ�ڵ�����Լ��ӽڵ������lateUpdateִ�н���,render��Ⱦ������ʼ
//      */
//     void SkyComponent::Render(Camera* camera)
//     {
//         if (!this->_canRenderer(camera))
//         {
//             return;
//         }
//         if (this->_cubeMapMtl == nullptr)
//         {
//             return;
//         }
//         //���²���
//         this->_node3D->setWorldPosition(0, 0, 0);
//         this->_node3D->setWorldScale(999, 999, 999);

//         const Mat4& matrix = this->_node3D->getWorldMatrix();
//         const Mat4& worldIT = this->_node3D->getWorldMatrixIT();
//         this->_cubeMapMtl->setModelWorldMatrix(matrix.data());
//         this->_cubeMapMtl->setModelWorldMatrixIT(worldIT.data());
//         BooGfx::GfxMaterial* gfxMaterial = this->_cubeMapMtl->getGfxMaterial();

//         size_t subMeshCount = this->_cubeMapMesh->getSubMeshCount();
//         for (size_t i = 0; i < subMeshCount; i++)
//         {
//             BooGfx::GfxMesh* gfxMesh = this->_cubeMapMesh->getGfxMesh(i);
//             if (gfxMesh == nullptr)
//             {
//                 continue;
//             }
//             BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getUuid(), gfxMaterial, gfxMesh);
//         }
//     }
//     void SkyComponent::OnDisable()
//     {
//         Renderer::OnDisable();
//     }
//     void SkyComponent::destroy()
//     {
//         Renderer::destroy();
//     }
//     SkyComponent::~SkyComponent()
//     {
//         this->_node3D = nullptr;
//         this->_cubeMapMesh = nullptr;
//     }
// }