#include "mesh-renderer.h"
#include "boo.h"
#include "log.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/texture-asset.h"
#include "core/scene/node-3d.h"
#include "core/gfx/gfx-manager.h"
#include "core/renderer/camera.h"

namespace Boo
{
    MeshRenderer::MeshRenderer(std::string name, Node *node, std::string uuid) : Renderer(name, node, uuid),
                                                                                 _meshAsset(nullptr),
                                                                                 _materials({})
    {
        this->_layer = EComponentLayer::Layer3D;
        this->_node3D = dynamic_cast<Node3D *>(node);
        this->_meshAsset = nullptr;

        this->_createDefaultMaterial();
    }
    void MeshRenderer::_createDefaultMaterial()
    {
        this->_materials.clear();
        MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::Unlit));
        MaterialAsset *defaultMtl = assetManager->cloneMaterial(mtl);
        defaultMtl->setTexture(nullptr);
        this->_materials.push_back(defaultMtl);
    }

    void MeshRenderer::OnAwake()
    {
        Renderer::OnAwake();
    }

    void MeshRenderer::OnEnable()
    {
        Renderer::OnEnable();
    }
    void MeshRenderer::setMesh(std::string path)
    {
        Asset *asset = assetManager->getAsset(path);
        this->setMesh(dynamic_cast<MeshAsset *>(asset));
    }
    void MeshRenderer::setMesh(MeshAsset *meshAsset)
    {
        if (meshAsset == nullptr)
        {
            LOGW("[Boo:MeshRenderer]::Cannot set mesh: mesh asset is null");
            return;
        }
        this->_meshAsset = meshAsset;
        size_t subMeshCount = this->_meshAsset->getSubMeshCount();
        if (subMeshCount > this->_materials.size())
        {
            MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::Unlit));
            MaterialAsset *defaultMtl = assetManager->cloneMaterial(mtl);
            this->_materials.resize(subMeshCount, defaultMtl);
        }
    }
    void MeshRenderer::setMaterial(std::string path)
    {
        Asset *asset = assetManager->getAsset(path, true);
        this->setMaterial(0, dynamic_cast<MaterialAsset *>(asset));
    }
    void MeshRenderer::setMaterial(MaterialAsset *materialAsset)
    {
        this->setMaterial(0, materialAsset);
    }
    void MeshRenderer::setMaterial(int index, std::string path)
    {
        Asset *asset = assetManager->getAsset(path, true);
        this->setMaterial(index, dynamic_cast<MaterialAsset *>(asset));
    }
    void MeshRenderer::setMaterial(int index, MaterialAsset *materialAsset)
    {
        if (this->_meshAsset == nullptr)
        {
            LOGW("[Boo:MeshRenderer]::Cannot set material: mesh asset is null");
            return;
        }
        if (index < 0 || index >= this->_materials.size())
        {
            LOGW("[Boo:MeshRenderer]::Material index out of range");
            return;
        }
        MaterialAsset *material = this->_materials[index];
        if (material == nullptr)
        {
            MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::Unlit));
            MaterialAsset *defaultMtl = assetManager->cloneMaterial(mtl);
            defaultMtl->setTexture(nullptr);
            this->_materials[index] = defaultMtl;
        }
        if (materialAsset == nullptr)
        {
            return;
        }
        material->sync(materialAsset);
    }
    void MeshRenderer::setTexture(std::string path)
    {
        Asset *asset = assetManager->getAsset(path, true);
        this->setTexture(dynamic_cast<TextureAsset *>(asset));
    }
    void MeshRenderer::setTexture(TextureAsset *texture)
    {
        if (texture == nullptr)
        {
            LOGW("[Boo:MeshRenderer]::Cannot set texture: texture asset is null");
            return;
        }
        this->_materials[0]->setTexture(texture);
    }
    std::vector<MaterialAsset *> MeshRenderer::getMaterials()
    {
        return this->_materials;
    }
    MaterialAsset *MeshRenderer::getMaterial()
    {
        return this->getMaterial(0);
    }
    MaterialAsset *MeshRenderer::getMaterial(int index)
    {
        if (index < 0 || index >= this->_materials.size())
        {
            LOGW("[Boo:MeshRenderer]::Material index out of range");
            return nullptr;
        }
        return this->_materials[index];
    }
    void MeshRenderer::Update(float deltaTime)
    {
        Renderer::Update(deltaTime);
    }
    void MeshRenderer::LateUpdate(float deltaTime)
    {
        Renderer::LateUpdate(deltaTime);
    }
    /**
     * @brief 组件渲染函数
     * 当前节点组件以及子节点组件的lateUpdate执行结束,render渲染函数开始
     */
    void MeshRenderer::Render(Camera *camera)
    {
        if (this->_meshAsset == nullptr)
        {
            LOGW("[Boo:MeshRenderer]::Cannot render: mesh asset is null");
            return;
        }
        if (this->_materials.empty())
        {
            LOGW("[Boo:MeshRenderer]::Cannot render: materials list is empty");
            return;
        }

        const Mat4 &matrix = this->_node3D->getWorldMatrix();
        const Mat4 &worldIT = this->_node3D->getWorldMatrixIT();
        size_t subMeshCount = this->_meshAsset->getSubMeshCount();
        for (size_t i = 0; i < subMeshCount; i++)
        {
            if (i >= this->_materials.size() || i >= subMeshCount)
            {
                continue;
            }
            if (this->_materials[i] == nullptr)
            {
                continue;
            }
            BooGfx::GfxMesh *gfxMesh = this->_meshAsset->getGfxMesh(i);
            BooGfx::GfxMaterial *gfxMaterial = this->_materials[i]->getGfxMaterial();

            if (gfxMesh == nullptr || gfxMaterial == nullptr)
            {
                continue;
            }
            // std::cout << "Render subMesh "<< this->_node->getName() << " " << i << std::endl;
            this->_materials[i]->setModelWorldMatrix(matrix.data());
            this->_materials[i]->setModelWorldMatrixIT(worldIT.data());
            BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), gfxMaterial, gfxMesh);
        }
        // 增加渲染物体数量
        // profiler->addObjectCount(1);
    }
    void MeshRenderer::_clearMaterials()
    {
        for (int i = 0; i < this->_materials.size(); i++)
        {
            if (this->_materials[i] != nullptr)
            {
                this->_materials[i]->destroy();
                delete this->_materials[i];
                this->_materials[i] = nullptr;
            }
        }
        this->_materials.clear();
    }

    void MeshRenderer::OnDisable()
    {
        Renderer::OnDisable();
    }
    void MeshRenderer::OnDestroy()
    {
        Renderer::OnDestroy();
    }
    MeshRenderer::~MeshRenderer()
    {
        this->_clearMaterials();
        this->_node3D = nullptr;
        this->_meshAsset = nullptr;
    }
} // namespace Boo
