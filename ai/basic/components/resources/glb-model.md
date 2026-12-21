# GLBModel 模型、蒙皮与动画

[组件声明](../../../../engine/core/components/3d/glb-model.h) · [GLBAsset](../../asset/resources/glb-asset.md) · [MeshRenderer](../../renderer/resources/mesh-renderer.md)

打开场景后调用 `showCornfield(scene->getRoot3D())`。示例资源位于 MyDream 的 `Project/assets/dream/field/harvest.glb`。已有 3D 相机时复用它。

```cpp
#include "boo.h"
#include "core/scene/node-3d.h"
#include "core/renderer/camera.h"
#include "core/asset/glb-asset.h"
#include "core/components/3d/glb-model.h"

void showCornfield(Boo::Node3D* root) {
    if (!root) return;
    auto* glb = dynamic_cast<Boo::GLBAsset*>(
        Boo::assetManager->loadAsset("dream/field/harvest.glb"));
    if (!glb || glb->getMeshAssets().empty()) return;

    auto* eye = new Boo::Node3D("Camera3D");
    eye->setPosition(0, 5, 5);
    eye->setEulerAngles(-45, 0, 0);
    root->addChild(eye);
    auto* camera = dynamic_cast<Boo::Camera*>(eye->addComponent("Camera"));
    if (!camera) return;
    camera->addGroupID(Boo::ENodeGroup::Node3D);
    camera->setProjection(Boo::ECameraProjection::Perspective);
    camera->setPriority(0);

    auto* node = new Boo::Node3D("Cornfield");
    root->addChild(node);
    auto* model = dynamic_cast<Boo::GLBModel*>(node->addComponent("GLBModel"));
    if (model) model->setGLB(glb);
}
```

- 已有资源用 `setGLB(glb)`，直接加载用 `setGLB(path)`。分帧加载用 `setGLBAsync(path, mtlPath)`，回调捕获组件，加载完成前保持组件存活。
- 三种调用都可传第二个参数指定材质路径，默认使用 `AssetBuiltinMaterial::Unlit`。组件递归创建 Node3D、应用局部矩阵，为带网格的节点挂载 MeshRenderer，按子网格设置渲染类型和 `mainTexture`。当前不自动应用完整 PBR 参数。
- 整体移动或缩放请操作宿主节点。重复调用会追加子树，替换模型时先清理旧模型节点或销毁旧宿主。无需再给宿主手动挂 MeshRenderer。

带 skin 的节点自动创建 SkinnedMeshRenderer；有效动画片段注册到宿主 Animation。加载后显式 play(实际片段名)，详见 [Animation](../../animation/SKILL.md)。当前不自动应用完整 PBR 参数。