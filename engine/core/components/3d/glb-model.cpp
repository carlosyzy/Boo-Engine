#include "glb-model.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-3d.h"
#include "core/asset/glb-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/texture-asset.h"
#include "core/asset/skeleton-asset.h"
#include "core/asset/animation-asset.h"
#include "core/animation/animation.h"
#include "core/renderer/3d/mesh-renderer.h"
#include "core/renderer/3d/skinned-mesh-renderer.h"

namespace Boo
{
    GLBModel::GLBModel(std::string name, Node *node, std::string uuid) : Component(name, node, uuid)
    {
        this->_layer = EComponentLayer::Layer3D;
        this->_node3D = dynamic_cast<Node3D *>(node);
    }
    void GLBModel::OnAwake() {}
    void GLBModel::OnEnable() {}
    void GLBModel::setGLB(std::string glbAssetPath, std::string defaultMtlPath)
    {
        Asset *asset = assetManager->getAsset(glbAssetPath, true);
        this->setGLB(dynamic_cast<GLBAsset *>(asset), defaultMtlPath);
    }
    void GLBModel::setGLBAsync(std::string glbAssetPath, std::string defaultMtlPath)
    {
        this->_cleanAsyncLoadCall();
        if (glbAssetPath.empty())
        {
            LOGE("[Boo:GLBModel]::Cannot set glb asset: defaultMtlPath is empty");
            return;
        }
        this->_asyncGLBId = assetManager->asyncLoadAssets(
            {glbAssetPath, defaultMtlPath}, [this](int progress, int total)
            { LOGI("[Boo:GLBModel]::Loading glb asset: %d/%d", progress, total); },
            [this, glbAssetPath, defaultMtlPath](std::vector<Asset *> assets)
            { this->setGLB(glbAssetPath, defaultMtlPath); });
    }

    void GLBModel::setGLB(GLBAsset *glbAsset, std::string defaultMtlPath)
    {
        if (glbAsset == nullptr)
        {
            LOGI("[Boo:GLBModel]::GLB asset is null");
            return;
        }
        this->_cleanAsyncLoadCall();
        this->_glbNodes.clear();
        this->_glbAsset = glbAsset;
        // const std::vector<FGlbNode>& nodes = this->_glbAsse->getNodes();
        //
        // const std::vector<MeshAsset*>& meshs = glbAsset->getMeshAssets();
        // const std::vector<TextureAsset*>& textures = glbAsset->getTextureAssets();
        // const std::vector<FAssetGlftMaterial*>& materials = glbAsset->getMaterialAssets();
        //  meshs, materials, textures
        const FGlbNodeTree &sceneTree = glbAsset->getSceneTree();
        this->_glbNodes.resize(this->_glbAsset->getNodes().size(), nullptr);
        this->_parseNodes(this->_node3D, defaultMtlPath, sceneTree);
        const auto &nodes = _glbAsset->getNodes();
        const auto &roots = _glbAsset->getSkeletonRoots();
        for (size_t i = 0; i < nodes.size(); ++i)
        {
            if (!_glbNodes[i] || nodes[i].skinIndex < 0 ||
                size_t(nodes[i].skinIndex) >= roots.size())
            {
                continue;
            }
            auto *renderer = dynamic_cast<SkinnedMeshRenderer *>(
                _glbNodes[i]->getComponent("SkinnedMeshRenderer"));
            const int32_t root = roots[nodes[i].skinIndex];
            if (renderer && root >= 0 && size_t(root) < _glbNodes.size())
            {
                renderer->setSkeletonRoot(_glbNodes[root]);
            }
        }
        this->_setupAnimation();
    }

    void GLBModel::_setupAnimation()
    {
        // Animation paths are relative to this model container, covering all
        // skeleton roots and ordinary animated nodes created by this GLBModel.
        auto *animation = dynamic_cast<Animation *>(_node3D->getComponent("Animation"));
        if (animation && animation->getUuid() == _animationUuid)
        {
            for (const auto &[name, clip] : _registeredClips)
            {
                if (animation->getClip(name) == clip)
                {
                    animation->removeClip(name);
                }
            }
        }
        _registeredClips.clear();

        const auto &clips = _glbAsset->getAnimationAssets();
        for (size_t i = 0; i < clips.size(); ++i)
        {
            auto *clip = clips[i];
            if (!clip || clip->getChannels().empty())
            {
                continue;
            }
            if (!animation)
            {
                animation = dynamic_cast<Animation *>(_node3D->addComponent("Animation"));
                if (!animation)
                {
                    LOGE("GLBModel: cannot create Animation component");
                    return;
                }
            }
            std::string name = clip->getName();
            if (name.empty())
            {
                name = "Animation " + std::to_string(i);
            }
            const std::string baseName = name;
            for (size_t suffix = 1; animation->getClip(name); ++suffix)
            {
                name = baseName + " (" + std::to_string(suffix) + ")";
            }
            if (animation->addClip(name, clip))
            {
                _registeredClips.emplace(name, clip);
            }
            else
            {
                LOGW("GLBModel: unsupported or invalid animation: %s", name.c_str());
            }
        }
        _animationUuid = animation ? animation->getUuid() : std::string();
        if (animation)
        {
            animation->rebind();
        }
    }

    void GLBModel::_parseNodes(Node3D *parent, std::string defaultMtlPath,
                               const FGlbNodeTree &nodeTree)
    {
        if (parent == nullptr)
        {
            LOGE("[Boo:GLBModel]::Cannot parse node: parent is null");
            return;
        }
        if (nodeTree.children.empty())
        {
            // 无子节点，直接返回
            return;
        }
        const std::vector<FGlbNode> &nodes = this->_glbAsset->getNodes();
        for (const auto &child : nodeTree.children)
        {
            size_t nodeIdx = child.nodeIdx;
            if (nodeIdx >= nodes.size())
            {
                LOGE("[Boo:GLBModel]::Invalid node index: %d", nodeIdx);
                continue;
            }
            FGlbNode glbNode = nodes[nodeIdx];
            Node3D *node3D = new Node3D(glbNode.name);
            parent->addChild(node3D);
            this->_glbNodes[nodeIdx] = node3D;
            node3D->setMatrix(glbNode.local);
            if (glbNode.meshIndex >= 0)
            {
                if (glbNode.skinIndex >= 0)
                {
                    // 有蒙皮信息的网格渲染器
                    this->_parseSkinnedMeshRenderer(node3D, defaultMtlPath, glbNode);
                }
                else
                {
                    // 无蒙皮信息的网格渲染器
                    this->_parseMeshRenderer(node3D, defaultMtlPath, glbNode);
                }
            }
            this->_parseNodes(node3D, defaultMtlPath, child);
        }
    }
    void GLBModel::_parseMeshRenderer(Node3D *node3D, std::string defaultMtlPath, FGlbNode &glbNode)
    {
        if (node3D == nullptr || glbNode.meshIndex < 0)
        {
            LOGE("[Boo:GLBModel]::Cannot parse mesh renderer: invalid node3D or mesh index");
            return;
        }
        MeshRenderer *meshRenderer =
            dynamic_cast<MeshRenderer *>(node3D->addComponent("MeshRenderer"));
        if (meshRenderer == nullptr)
        {
            LOGE("[Boo:GLBModel]::Failed to create mesh renderer component");
            return;
        }
        const std::vector<MeshAsset *> &meshs = this->_glbAsset->getMeshAssets();
        // 设置网格
        MeshAsset *mesh = meshs[glbNode.meshIndex];
        if (mesh == nullptr)
        {
            LOGE("[Boo:GLBModel]::Mesh not found (index: %d)", glbNode.meshIndex);
            return;
        }
        meshRenderer->setMesh(mesh);

        // 设置材质
        Asset *asset = assetManager->getAsset(defaultMtlPath, true);
        if (asset == nullptr)
        {
            asset = assetManager->getAsset(AssetBuiltinMaterial::Unlit, true);
        }
        MaterialAsset *defaultMtl = dynamic_cast<MaterialAsset *>(asset);
        if (defaultMtl == nullptr)
        {
            LOGE("[Boo:GLBModel]::Material not found (path: %s)", defaultMtlPath.c_str());
            return;
        }
        const std::vector<FAssetGlftMaterial *> &materials = this->_glbAsset->getMaterialAssets();
        const std::vector<TextureAsset *> &textures = this->_glbAsset->getTextureAssets();
        for (size_t i = 0; i < glbNode.materialIndexs.size(); i++)
        {
            size_t index = glbNode.materialIndexs[i];
            if (index < 0 || index >= materials.size())
            {
                continue;
            }
            FAssetGlftMaterial *glMtlAsset = materials[index];
            if (glMtlAsset == nullptr)
            {
                continue;
            }
            meshRenderer->setMaterial(i, defaultMtl);
            MaterialAsset *_mlt = meshRenderer->getMaterial(i);
            if (_mlt == nullptr)
            {
            }
            _mlt->setRenderType(glMtlAsset->rendererType);
            _mlt->setTexture("mainTexture", this->_getTexture(glMtlAsset->baseTexture, textures));
            // _mlt->setTexture("normalTexture",this->_getTexture(glMtlAsset->normalTexture,
            // textures));
            // _mlt->setTexture("metallicRoughnessTexture",this->_getTexture(glMtlAsset->metallicRoughnessTexture,
            // textures));
            // _mlt->setProperty("baseColor",glMtlAsset->baseColor[0],glMtlAsset->baseColor[1],glMtlAsset->baseColor[2],glMtlAsset->baseColor[3]);
            // _mlt->setProperty("alphaCull",glMtlAsset->alphaCull);
            // _mlt->setProperty("metallic",glMtlAsset->metallic);
            // _mlt->setProperty("roughness",glMtlAsset->roughness);
        }
    }
    void GLBModel::_parseSkinnedMeshRenderer(Node3D *node3D, std::string defaultMtlPath,
                                             FGlbNode &glbNode)
    {
        if (node3D == nullptr || glbNode.meshIndex < 0)
        {
            LOGE("[Boo:GLBModel]::Cannot parse mesh renderer: invalid node3D or mesh index");
            return;
        }
        SkinnedMeshRenderer *skinnedMeshRenderer =
            dynamic_cast<SkinnedMeshRenderer *>(node3D->addComponent("SkinnedMeshRenderer"));
        if (skinnedMeshRenderer == nullptr)
        {
            LOGE("[Boo:GLBModel]::Failed to create mesh renderer component");
            return;
        }
        const std::vector<MeshAsset *> &meshs = this->_glbAsset->getMeshAssets();
        // 设置网格
        MeshAsset *mesh = meshs[glbNode.meshIndex];
        if (mesh == nullptr)
        {
            LOGE("[Boo:GLBModel]::Mesh not found (index: %d)", glbNode.meshIndex);
            return;
        }
        skinnedMeshRenderer->setMesh(mesh);
        // 设置skeleton
        const std::vector<SkeletonAsset *> &skeletons = this->_glbAsset->getSkeletonAssets();
        SkeletonAsset *skeleton = skeletons[glbNode.skinIndex];
        if (skeleton != nullptr)
        {
            skinnedMeshRenderer->setSkeleton(skeleton);
        }
        // 设置skeletonRoot
        const std::vector<int32_t> &skeletonRoots = this->_glbAsset->getSkeletonRoots();
        if (glbNode.skinIndex >= 0 && glbNode.skinIndex < skeletonRoots.size())
        {
            int32_t rootIdx = skeletonRoots[glbNode.skinIndex];
            if (rootIdx >= 0 && rootIdx < this->_glbNodes.size())
            {
                Node3D *rootNode = this->_glbNodes[rootIdx];
                skinnedMeshRenderer->setSkeletonRoot(rootNode != nullptr ? rootNode
                                                                         : this->_node3D);
            }
            else
            {
                skinnedMeshRenderer->setSkeletonRoot(this->_node3D);
            }
        }

        // 设置材质
        Asset *asset = assetManager->getAsset(defaultMtlPath, true);
        if (asset == nullptr)
        {
            asset = assetManager->getAsset(AssetBuiltinMaterial::Unlit, true);
        }
        MaterialAsset *defaultMtl = dynamic_cast<MaterialAsset *>(asset);
        if (defaultMtl == nullptr)
        {
            LOGE("[Boo:GLBModel]::Material not found (path: %s)", defaultMtlPath.c_str());
            return;
        }
        const std::vector<FAssetGlftMaterial *> &materials = this->_glbAsset->getMaterialAssets();
        const std::vector<TextureAsset *> &textures = this->_glbAsset->getTextureAssets();
        for (size_t i = 0; i < glbNode.materialIndexs.size(); i++)
        {
            size_t index = glbNode.materialIndexs[i];
            if (index < 0 || index >= materials.size())
            {
                continue;
            }
            FAssetGlftMaterial *glMtlAsset = materials[index];
            if (glMtlAsset == nullptr)
            {
                continue;
            }
            skinnedMeshRenderer->setMaterial(i, defaultMtl);
            MaterialAsset *_mlt = skinnedMeshRenderer->getMaterial(i);
            if (_mlt == nullptr)
            {
            }
            _mlt->setRenderType(glMtlAsset->rendererType);
            _mlt->setTexture("mainTexture", this->_getTexture(glMtlAsset->baseTexture, textures));
            // _mlt->setTexture("normalTexture",this->_getTexture(glMtlAsset->normalTexture,
            // textures));
            // _mlt->setTexture("metallicRoughnessTexture",this->_getTexture(glMtlAsset->metallicRoughnessTexture,
            // textures));
            // _mlt->setProperty("baseColor",glMtlAsset->baseColor[0],glMtlAsset->baseColor[1],glMtlAsset->baseColor[2],glMtlAsset->baseColor[3]);
            // _mlt->setProperty("alphaCull",glMtlAsset->alphaCull);
            // _mlt->setProperty("metallic",glMtlAsset->metallic);
            // _mlt->setProperty("roughness",glMtlAsset->roughness);
        }
    }
    MeshAsset *GLBModel::_getMesh(const std::string &meshPath,
                                  const std::vector<MeshAsset *> &meshs)
    {
        for (const auto &mesh : meshs)
        {
            if (mesh->getPath() == meshPath)
            {
                return mesh;
            }
        }
        return nullptr;
    }
    TextureAsset *GLBModel::_getTexture(const std::string &texturePath,
                                        const std::vector<TextureAsset *> &textures)
    {
        for (const auto &texture : textures)
        {
            if (texture->getPath() == texturePath)
            {
                return texture;
            }
        }
        return nullptr;
    }
    void GLBModel::_cleanAsyncLoadCall()
    {
        assetManager->removeAsyncLoadCall(this->_asyncGLBId);
        this->_asyncGLBId = -1;
    }
    void GLBModel::OnDisable() {}
    void GLBModel::Update(float deltaTime) {}
    void GLBModel::LateUpdate(float deltaTime) {}
    void GLBModel::OnDestroy() {}

    GLBModel::~GLBModel() {}
} // namespace Boo