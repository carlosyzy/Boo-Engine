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
#include "core/component/component-register.h"
#include "core/renderer/3d/mesh-renderer.h"

namespace Boo
{
    class Node;
    class Node3D;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class AnimationAsset;
    class SkeletonAsset;

    class SkinnedMeshRenderer : public MeshRenderer
    {
    protected:
        Node3D *_skeletonRoot = nullptr;
        SkeletonAsset *_skeletonAsset = nullptr;
        std::vector<Node3D *> _jointNodes;
        std::vector<std::array<float, 16>> _skinMatrices;
        bool _bindingDirty = true;
        bool _bindJoints();

    public:
        SkinnedMeshRenderer(std::string name, Node *node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        /**
         * @brief 设置骨架资产
         * @param path 骨架资产路径
         */
        void setSkeleton(std::string path);
        void setSkeleton(SkeletonAsset *skeletonAsset);

        void setSkeletonRoot(Node3D *node);

        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        /**
         * @brief 组件渲染函数
         * 当前节点组件以及子节点组件的lateUpdate执行结束,render渲染函数开始
         */
        void Render(Camera *camera);
        void OnDisable() override;
        void OnDestroy() override;
        ~SkinnedMeshRenderer() override;
    };
    REGISTER_COMPONENT(SkinnedMeshRenderer, "Skinned Mesh Renderer Component")
} // namespace Boo