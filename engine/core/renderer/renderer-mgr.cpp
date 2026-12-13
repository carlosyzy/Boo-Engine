
#include "renderer-mgr.h"
#include "log.h"
#include "boo.h"
#include "core/scene/scene.h"
#include "core/scene/node.h"
#include "core/scene/node-2d.h"
#include "core/scene/node-3d.h"
#include "core/renderer/camera.h"
#include "core/renderer/renderer.h"
#include "core/renderer/ui/ui-mask.h"
#include "core/renderer/ui/ui-sprite.h"
#include "core/renderer/ui/ui-bmfont-text.h"
#include "core/renderer/3d/mesh-renderer.h"
#include "core/renderer/3d/sky-component.h"
#include "core/asset/material-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/screen/screen.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/renderer/gfx-renderer-camera.h"
#include "core/util/uuid-util.h"
namespace Boo
{

    RendererMgr *RendererMgr::getInstance()
    {
        static RendererMgr _instance;
        return &_instance;
    }
    RendererMgr::RendererMgr()
    {
        this->_uuid = UuidUtil::generateUUID();
        this->_matView = Mat4::identity();
        this->_matProj = Mat4::identity();
        this->_initialized= false;
    }
    void RendererMgr::init()
    {
        this->_initialized= true;
        this->_width = screen->getPhysicalWidth();
        this->_height = screen->getPhysicalHeight();

        this->_initDefaultMaterial();
        this->_initDefaultMesh();
        this->_initViewMatrix();
        this->_updateProjMatrix();
        this->_rendererCamera = BooGfx::GfxManager::getInstance()->createRendererCamera(this->_uuid, "present");

    }
    void RendererMgr::_initDefaultMaterial(){
        // 创建rt离屏纹理上屏材质
        MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UI));
        this->_material = assetManager->cloneMaterial(mtl);
        this->_material->setTexture("builtin::splash.png");
    }
    void RendererMgr::_initDefaultMesh(){
        // 创建rt离屏渲染网格
        this->_mesh = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
    }
    void RendererMgr::_initViewMatrix()
    {
        // 1. 获取节点世界矩阵的逆作为初始视图矩阵
        const Mat4 &worldMat = Mat4::identity();
        Mat4::inverse(worldMat, this->_matView);
        // 2. 从逆矩阵中提取 forward 向量（第2列的负值）
        // 列主序: m[col*4+row]
        // m02 = 第0列第2行, m06 = 第1列第2行, m10 = 第2列第2行
        Vec3 forward;
        forward.setX(-this->_matView.getM2());
        forward.setY(-this->_matView.getM6());
        forward.setZ(-this->_matView.getM10());
        // 3. 移除缩放: matView = matView × ScaleMatrix
        const Vec3 &worldScale{1.0, 1.0, 1.0};
        Mat4 scaleMat;
        scaleMat.scale(worldScale);
        Mat4 tempMat;
        Mat4::multiply(this->_matView, scaleMat, tempMat);
        this->_matView = tempMat;
    }
    void RendererMgr::resize(const int width, const int height)
    {
        if(!this->_initialized){
            return;
        }
        LOGI("[Boo:RendererMgr]::resize width:%d,height:%d",width, height);
        this->_width = width;
        this->_height = height;
        this->_updateProjMatrix();
        for (auto &camera : this->_cameras)
        {
            camera.second->resize(width, height);
        }
    }
    void RendererMgr::_updateProjMatrix()
    {
        float left = -(float)this->_width / 2.0f;
        float right = (float)this->_width / 2.0f;
        float top = -(float)this->_height / 2.0f;
        float bottom = (float)this->_height / 2.0f;
        Mat4::ortho(this->_matProj, left, right, bottom, top, -1000.0f, 1000.0f,-1.0f, 0);
    }

    void RendererMgr::mountCamera(Camera *camera)
    {
        if (this->_cameras.find(camera->getUuid()) != this->_cameras.end())
        {
            return;
        }
        this->_cameras[camera->getUuid()] = camera;
        this->_sortCameras();
        // LOGI("[Boo:RendererMgr]::Mount camera: %s", camera->getUuid().c_str());
    }
    void RendererMgr::unmountCamera(Camera *camera)
    {
        if (this->_cameras.find(camera->getUuid()) == this->_cameras.end())
        {
            return;
        }
        this->_cameras.erase(camera->getUuid());
        this->_sortCameras();
        // LOGI("[Boo:RendererMgr]::Unmount camera: %s", camera->getUuid().c_str());
    }
    void RendererMgr::_sortCameras()
    {
        this->_sortedCameras.clear();
        for (auto &camera : this->_cameras)
        {
            this->_sortedCameras.push_back(camera.second);
        }
        std::sort(this->_sortedCameras.begin(), this->_sortedCameras.end(), [](Camera *a, Camera *b)
                  { return a->getPriority() < b->getPriority(); });
    }
    void RendererMgr::render(Scene *scene)
    {
        BooGfx::GfxManager::getInstance()->updateRendererCamera(this->_rendererCamera, this->_matView.data(), this->_matProj.data(), this->_cameraPos);

        for (auto camera : this->_sortedCameras)
        {
           // 当前rt camera 渲染object提交
           this->_renderCameras(camera, scene);
        }
    }
    void RendererMgr::_renderCameras(Camera *camera, Scene *scene)
    {
        if (scene == nullptr||camera == nullptr||camera->getRendererCamera() == nullptr)
        {
            return;
        }
        if (!camera->getEnabledInHierarchy())
        {
            return;
        }
        //camera 渲染rt前的准备(矩阵更新)
        camera->RenderBefore();
        this->_walkNode3D(camera, scene->getRoot3D());
        this->_walkNode2D(camera, scene->getRoot2D());
        //camera 渲染rt提交后,自己上屏
        camera->RenderPresent(this->_rendererCamera);
    }
    void RendererMgr::_walkNode3D(Camera *camera, Node3D *node)
    {
        if (node == nullptr)
        {
            return;
        }
        if (!node->getActiveInHierarchy())
        {
            return;
        }
        if (!(node->getGroupId() & camera->getGroupIDs()))
        {
            return;
        }
        Vec3 worldScale = node->getWorldScale();
        if (worldScale.getX() == 0 || worldScale.getY() == 0)
        {
            // 缩放为0 不渲染
            return;
        }
        Renderer *renderer = node->getRenderer();
        if (renderer != nullptr && renderer->getEnabledInHierarchy())
        {
            renderer->Render(camera);
        }
        std::vector<Node *> &nodes = node->getChildren();
        for (auto node : nodes)
        {
            if (node->getLayer() == ENodeLayer::Node3D)
            {
                this->_walkNode3D(camera, static_cast<Node3D *>(node));
            }
        }
    }
    void RendererMgr::_walkNode2D(Camera *camera, Node2D *node)
    {
        if (node == nullptr)
        {
            return;
        }
        if (!node->getActiveInHierarchy())
        {
            return;
        }
        if (!(node->getGroupId() & camera->getGroupIDs()))
        {
            return;
        }
        Vec3 worldScale = node->getWorldScale();
        if (worldScale.getX() == 0 || worldScale.getY() == 0)
        {
            // 缩放为0 不渲染
            return;
        }
        Renderer *renderer = node->getRenderer();
        if (renderer != nullptr && renderer->getEnabledInHierarchy())
        {
            renderer->Render(camera);
        }
        std::vector<Node *> &nodes = node->getChildren();
        for (auto node : nodes)
        {
            if (node->getLayer() == ENodeLayer::Node2D)
            {
                this->_walkNode2D(camera, static_cast<Node2D *>(node));
            }
        }
        if (renderer != nullptr && renderer->getEnabledInHierarchy())
        {
            if (renderer->getName() == "UIMask")
            {
                static_cast<UIMask *>(renderer)->lateRender(camera);
            }
        }
    }
    RendererMgr::~RendererMgr()
    {
    }

} // namespace Boo
