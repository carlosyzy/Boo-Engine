#include "skinned-mesh-renderer.h"
#include "boo.h"
#include "core/gfx/base/gfx-material.h"
#include <cmath>
#include "log.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/texture-asset.h"
#include "core/asset/skeleton-asset.h"
#include "core/asset/animation-asset.h"
#include "core/scene/node-3d.h"
#include "core/gfx/gfx-manager.h"
#include "core/renderer/camera.h"

namespace Boo
{
    SkinnedMeshRenderer::SkinnedMeshRenderer(std::string name, Node *node, std::string uuid)
        : MeshRenderer(name, node, uuid), _skeletonRoot(nullptr)
    {
    }

    void SkinnedMeshRenderer::OnAwake()
    {
        MeshRenderer::OnAwake();
    }

    void SkinnedMeshRenderer::OnEnable()
    {
        MeshRenderer::OnEnable();
    }

    /**
     * @brief 设置骨骼资产
     * @param path 骨架资产路径
     */
    void SkinnedMeshRenderer::setSkeleton(std::string path)
    {
        Asset *asset = assetManager->getAsset(path);
        this->setSkeleton(dynamic_cast<SkeletonAsset *>(asset));
    }

    void SkinnedMeshRenderer::setSkeleton(SkeletonAsset *skeletonAsset)
    {
        this->_skeletonAsset = skeletonAsset;
        _bindingDirty = true;
    }

    void SkinnedMeshRenderer::setSkeletonRoot(Node3D *node)
    {
        this->_skeletonRoot = node;
        _bindingDirty = true;
    }

    void SkinnedMeshRenderer::Update(float deltaTime)
    {
        MeshRenderer::Update(deltaTime);
    }

    void SkinnedMeshRenderer::LateUpdate(float deltaTime)
    {
        MeshRenderer::LateUpdate(deltaTime);
    }

    /**
     * @brief 组件渲染函数
     * 当前节点组件以及子节点组件的lateUpdate执行结束,render渲染函数开始
     */
    bool SkinnedMeshRenderer::_bindJoints()
    {
        _jointNodes.clear();
        _skinMatrices.clear();
        if (!_skeletonRoot || !_skeletonAsset)
        {
            return false;
        }
        for (const auto &joint : _skeletonAsset->getJoints())
        {
            Node3D *node = _skeletonRoot;
            const auto slash = joint.path.find('/');
            if (joint.path.substr(0, slash) != node->getName())
            {
                return false;
            }
            for (size_t begin = slash; begin != std::string::npos;)
            {
                const size_t end = joint.path.find('/', begin + 1);
                const auto name =
                    joint.path.substr(begin + 1, end == std::string::npos ? end : end - begin - 1);
                Node3D *match = nullptr;
                for (auto *child : node->getChildren())
                {
                    if (child->getName() != name)
                    {
                        continue;
                    }
                    if (match)
                    {
                        return false;
                    }
                    match = dynamic_cast<Node3D *>(child);
                }
                if (!match)
                {
                    return false;
                }
                node = match;
                begin = end;
            }
            _jointNodes.push_back(node);
        }
        _skinMatrices.resize(_jointNodes.size());
        return !_jointNodes.empty();
    }

    void SkinnedMeshRenderer::Render(Camera *camera)
    {
        if (_bindingDirty)
        {
            _bindingDirty = false;
            if (!_bindJoints())
            {
                _jointNodes.clear();
                LOGE("SkinnedMeshRenderer: cannot bind skeleton joints");
            }
        }
        if (_jointNodes.empty() || !_skeletonAsset || !_meshAsset)
        {
            return;
        }
        const auto &world = _node3D->getWorldMatrix();
        const auto &matrix = world.data();
        const float determinant = matrix[0] * (matrix[5] * matrix[10] - matrix[9] * matrix[6]) -
                                  matrix[4] * (matrix[1] * matrix[10] - matrix[9] * matrix[2]) +
                                  matrix[8] * (matrix[1] * matrix[6] - matrix[5] * matrix[2]);
        if (!std::isfinite(determinant) || std::abs(determinant) < 1e-12f)
        {
            return;
        }
        Mat4 invMesh;
        Mat4::inverse(world, invMesh);
        const auto &joints = _skeletonAsset->getJoints();
        for (size_t i = 0; i < joints.size(); ++i)
        {
            Mat4 jointBind, skin;
            Mat4::multiply(joints[i].inverseBindMatrix, _jointNodes[i]->getWorldMatrix(),
                           jointBind);
            Mat4::multiply(jointBind, invMesh, skin);
            _skinMatrices[i] = skin.data();
        }
        for (auto *material : _materials)
        {
            if (material && material->getGfxMaterial())
            {
                material->setSkinMatrices(_skinMatrices);
            }
        }
        MeshRenderer::Render(camera);
    }

    void SkinnedMeshRenderer::OnDisable()
    {
        MeshRenderer::OnDisable();
    }

    void SkinnedMeshRenderer::OnDestroy()
    {
        MeshRenderer::OnDestroy();
    }

    SkinnedMeshRenderer::~SkinnedMeshRenderer()
    {
        // this->_clearMaterials();
        // this->_node3D = nullptr;
        // this->_meshAsset = nullptr;
    }
} // namespace Boo
