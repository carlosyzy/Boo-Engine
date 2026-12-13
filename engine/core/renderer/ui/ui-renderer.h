#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <array>
#include <cstdint>
#include "core/renderer/renderer.h"
#include "core/math/mat4.h"
namespace Boo
{
    struct UIAtlasFrame
    {
        // 原始图集帧的宽度
        float sourceWidth=0.0f;
        float sourceHeight=0.0f;
        // 原始图集帧的uv坐标
        float sourceUVX=0.0f;
        float sourceUVY=0.0f;
        float sourceUVWidth=1.0f;
        float sourceUVHeight=1.0f;
        // 裁减透明后的uv坐标 使用原图尺寸,偏移已经包含在那,如果图片有透明裁减,可能会包含其他图片像素
        float colorUVX=0.0f;
        float colorUVY=0.0f;
        float colorUVWidth=1.0f;
        float colorUVHeight=1.0f;
        // 纹理是否旋转
        float rotated=0.0f;
    };

    class Node;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class Node2D;

    class UIRenderer : public Renderer
    {
    private:
    protected:
        Node2D *_node2D;
        Mat4 _uiViewMatrix;
    public:
        UIRenderer(std::string name, Node *node, std::string uuid = "");

        void OnAwake() override;
        void OnEnable() override;
        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        /**
         * @brief 组件渲染函数
         * 当前节点组件以及子节点组件的lateUpdate执行结束,render渲染函数开始
         */
        void Render(Camera *camera) override;
        void OnDisable() override;
        void OnDestroy() override;
        ~UIRenderer() override;
    };
} // namespace Boo
