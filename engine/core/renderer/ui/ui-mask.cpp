#include "ui-mask.h"
#include "boo.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/scene/node.h"
#include "core/scene/node-2d.h"
#include "core/asset/texture-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/asset-manager.h"
#include "core/renderer/camera.h"

namespace Boo
{

    UIMask::UIMask(std::string name, Node *node, std::string uuid) : UIRenderer(name, node, uuid),
                                                                     _maskMesh(nullptr),
                                                                     _addMaterialAsset(nullptr),
                                                                     _subMaterialAsset(nullptr)
    {
        // 默认纹理
        this->_addMaterialAsset = nullptr;
        this->_subMaterialAsset = nullptr;
        this->_maskMesh = nullptr;
        // 默认UI材质
        this->_createDefaultMaterial();
        // 默认UI网格
        this->_createDefaultMesh();
    }
    void UIMask::_createDefaultMaterial()
    {
        MaterialAsset *mtlAdd = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UIMaskAdd));
        this->_addMaterialAsset = assetManager->cloneMaterial(mtlAdd);

        MaterialAsset *mtlSub = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UIMaskSub));
        this->_subMaterialAsset = assetManager->cloneMaterial(mtlSub);
    }

    void UIMask::_createDefaultMesh()
    {
        this->_maskMesh = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
    }

    void UIMask::OnAwake()
    {
        UIRenderer::OnAwake();
    }
    void UIMask::OnEnable()
    {
        UIRenderer::OnEnable();
        this->_updateUIViewMatrix();
    }
    void UIMask::Update(float deltaTime)
    {
        UIRenderer::Update(deltaTime);
    }
    void UIMask::LateUpdate(float deltaTime)
    {
        UIRenderer::LateUpdate(deltaTime);
    }
    void UIMask::Render(Camera *camera)
    {
        UIRenderer::Render(camera);
        if (this->_node->hasFrameTransformFlag() || screen->hasFrameTransformFlag())
		{
			//  后续添加节点层级alpha测试
			this->_updateUIViewMatrix();
		}
        if (this->_node2D->getSize().getHeight() <= 0 || this->_node2D->getSize().getWidth() <= 0)
        {
            return; // 节点不可见
        }
        if (this->_addMaterialAsset == nullptr || this->_subMaterialAsset == nullptr || this->_maskMesh == nullptr)
        {
            return;
        }
        BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_addMaterialAsset->getGfxMaterial(), this->_maskMesh->getGfxMesh(0));
    }
    void UIMask::lateRender(Camera *camera)
    {
        if (this->_node2D->getSize().getHeight() <= 0 || this->_node2D->getSize().getWidth() <= 0)
        {
            return; // 节点不可见
        }
        if (this->_addMaterialAsset == nullptr || this->_subMaterialAsset == nullptr || this->_maskMesh == nullptr)
        {
            return;
        }
        BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_subMaterialAsset->getGfxMaterial(), this->_maskMesh->getGfxMesh(0));
    }
    void UIMask::_updateUIViewMatrix()
    {
        const Mat4 &matrix = this->_node2D->getUIWorldMatrix();
        Mat4::multiply(matrix, screen->getDesignFitPhysicalMatrix(), this->_uiViewMatrix);
        if (this->_addMaterialAsset != nullptr)
        {
            this->_addMaterialAsset->setModelWorldMatrix(this->_uiViewMatrix.data());
        }
        if (this->_subMaterialAsset != nullptr)
        {
            this->_subMaterialAsset->setModelWorldMatrix(this->_uiViewMatrix.data());
        }
    }
    void UIMask::OnDisable()
    {
        UIRenderer::OnDisable();
    }
    void UIMask::OnDestroy()
    {
        UIRenderer::OnDestroy();
        // 材质是每个渲染组件的独立资源,组件销毁时需要销毁
        if (this->_addMaterialAsset != nullptr)
        {
            this->_addMaterialAsset->destroy();
            this->_addMaterialAsset = nullptr;
        }
        if (this->_subMaterialAsset != nullptr)
        {
            this->_subMaterialAsset->destroy();
            this->_subMaterialAsset = nullptr;
        }
        // 网格是全局的,不需要销毁
        this->_maskMesh = nullptr;
    }
    UIMask::~UIMask()
    {
    }

} // namespace Boo
