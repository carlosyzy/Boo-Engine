#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <unordered_map>
#include "core/math/mat4.h"
namespace BooGfx
{
    class GfxRendererCamera;
    class GfxMesh;
    class GfxMaterial;
    class GfxShader;
}
namespace Boo
{

    class Camera;
    class Node;
    class Node2D;
    class Node3D;
    class Scene;
    class MaterialAsset;
    class MeshAsset;
    class RendererMgr
    {
    private:
        RendererMgr(const RendererMgr &) = delete;            // 禁用拷贝构造
        RendererMgr &operator=(const RendererMgr &) = delete; // 禁用赋值操作符
        RendererMgr();                                        // 构造函数设为私有
        ~RendererMgr();
        
    private:
        // 上屏渲染默认属性值
        std::string _uuid;
        bool _initialized= false;
        int _width = 0;
        int _height = 0;
        Mat4 _matView = Mat4::identity();
        Mat4 _matProj = Mat4::identity();
        MaterialAsset *_material = nullptr;
        MeshAsset *_mesh = nullptr;
        std::array<float, 4> _cameraPos = {0.0f, 0.0f, 0.0f, 0.0f};
        void _initDefaultMaterial();
        void _initDefaultMesh();
        void _initViewMatrix();
        void _updateProjMatrix();
    private:
        /**
         * 相机渲染相机
         */
        BooGfx::GfxRendererCamera *_rendererCamera = nullptr;
        /**
         * @brief 相机系统
         */
        std::unordered_map<std::string, Camera *> _cameras;
        std::vector<Camera *> _sortedCameras; // 新增：缓存排好序的相机列表
        void _sortCameras();
        void _renderCameras(Camera *camera, Scene *scene);
        void _walkNode3D(Camera *camera, Node3D *node);
        void _walkNode2D(Camera *camera, Node2D *node);

    public:
        static RendererMgr *getInstance();
        void init();
        void mountCamera(Camera *camera);
        void unmountCamera(Camera *camera);
        void resize(const int width, const int height);
        void render(Scene *scene);
    };

} // namespace Boo
