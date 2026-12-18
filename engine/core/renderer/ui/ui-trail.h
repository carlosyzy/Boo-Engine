#pragma once
#include <deque>
#include <array>
#include <vector>
#include "core/component/component-register.h"
#include "core/math/vec3.h"
#include "core/math/mat4.h"
#include "core/math/color.h"
#include "core/asset/mesh-asset.h"
#include "core/renderer/ui/ui-renderer.h"



namespace Boo
{
    class Node;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class AtlasAsset;

    struct FUITrailPoint
    {
        float time = 0;
        float x = 0;
        float y = 0;
    };

    // 世界/设计坐标拖尾，不乘节点尺寸或缩放；默认白色，宽10，生命周期1秒。
    class UITrail : public UIRenderer
    {
    private:
        // 默认私有资产成员
        MaterialAsset *_materialAsset = nullptr; // 本组件独占
        TextureAsset *_textureAsset = nullptr;   // 默认白贴图，共享
        MeshAsset *_meshAsset = nullptr;         // 本组件独占的动态网格
        AtlasAsset *_atlasAsset = nullptr;       // 默认白贴图，共享
        UIAtlasFrame _atlasFrame{};
        FMeshPrimitive _primitive{};
        void _createDefaultMaterial();
        void _createDefaultMesh();
        void _resetAtlasFrame();

    private:
        // 默认私有拖尾路径,网格更新成员
        std::deque<FUITrailPoint> _points; // 最新在头，最旧在尾
        std::vector<Vec3> _trailPaths;
        std::vector<Vec3> _offsets;
        std::vector<float> _arcLengths; // 复用采样暂存区
        bool _geometryDirty = true;
        void _updatePoint(float deltaTime);
        void _updateTrailPath();
        void _updateTrailMesh();

    private:
        // 默认私有拖尾控制参数
        int _density = 10; // 路径点数：10个截面，9段，每段6个顶点
        int _width = 10;
        float _lifeTime = 1.0f;
        bool _isPlaying = false;
        Color _color;
        int _asyncTextureId = -1;
        void _updateAtlasFrameData(std::string frameName);
        void _cleanAsyncLoadCall();

    public:
        UITrail(std::string name, Node *node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void Render(Camera *camera) override;
        void OnDisable() override;
        void OnDestroy() override;
        ~UITrail() override;
    public:
        void play();
        void stop(); // 立即清除，重新播放不连接旧历史
        void setWidth(int width);
        void setLifeTime(float lifeTime);
        void setColor(Color &color);
        void setColor(std::string color);
        void setColor(float r, float g, float b, float a);
        /**
         * @brief 设置渲染器的纹理
         *
         * @param texture
         */
        void setTexture(std::string path);
        void setTexture(TextureAsset *texture);
        void setTextureAsync(std::string path);

        /**
         * @brief 设置渲染器的图集帧
         * 目前只支持设置默认贴图,也就是第一张纹理,不支持设置其他贴图
         * @param atlasFrame
         */
        void setAtlasFrame(std::string path, std::string frameName);
        void setAtlasFrame(AtlasAsset *atlas, std::string frameName);
        void setAtlasFrameAsync(std::string path, std::string frameName);
        /**
         * @brief 设置渲染器的材质
         *
         * @param material
         */
        void setMaterial(std::string material);
        void setMaterial(MaterialAsset *material);
    };
    REGISTER_COMPONENT(UITrail, "UI Trail Component")
}
