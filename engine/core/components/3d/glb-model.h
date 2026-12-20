#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <array>
#include <cstdint>
#include "core/component/component.h"
#include "core/component/component-register.h"

namespace Boo
{
    class Node;
    class MaterialAsset;
    class TextureAsset;
    class Node3D;
    class MeshAsset;
    class MeshRenderer;
    class GLBAsset;
    class Animation;
    class AnimationAsset;
    struct FGlbNode;
    struct FGlbNodeTree;
    struct FAssetGlftMaterial;

    class GLBModel : public Component
    {
    private:
        Node3D *_node3D;
        GLBAsset *_glbAsset = nullptr;
        /**
         * @brief 所有节点3D列表
         * 用于存储所有节点3D，与GLB资产中的节点对应关系 索引对应
         */
        std::vector<Node3D *> _glbNodes;
        void _parseNodes(Node3D *parent, std::string defaultMtlPath, const FGlbNodeTree &nodeTree);
        void _parseMeshRenderer(Node3D *node3D, std::string defaultMtlPath, FGlbNode &glbNode);
        void _parseSkinnedMeshRenderer(Node3D *node3D, std::string defaultMtlPath,
                                       FGlbNode &glbNode);
        MeshAsset *_getMesh(const std::string &meshUuid, const std::vector<MeshAsset *> &meshs);
        TextureAsset *_getTexture(const std::string &texturePath,
                                  const std::vector<TextureAsset *> &textures);

        int _asyncGLBId = -1;
        void _cleanAsyncLoadCall();
        void _setupAnimation();
        std::map<std::string, AnimationAsset *> _registeredClips;
        std::string _animationUuid;

    public:
        GLBModel(std::string name, Node *node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        /**
         * @brief 设置GLB资产
         * @param glbAssetPath GLB资产路径
         * @param mtlPath 材质资产路径 默认使用的材质资产路径
         */
        void setGLB(std::string glbAssetPath, std::string mtlPath = "");
        void setGLB(GLBAsset *glbAsset, std::string mtlPath = "");
        /**
         * @brief 异步设置GLB资产
         * @param glbAssetPath GLB资产路径
         * @param mtlPath 材质资产路径 默认使用的材质资产路径
         */
        void setGLBAsync(std::string glbAssetPath, std::string mtlPath = "");

        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void OnDisable() override;
        void OnDestroy() override;

        ~GLBModel() override;
    };
    REGISTER_COMPONENT(GLBModel, "GLBModel");
} // namespace Boo