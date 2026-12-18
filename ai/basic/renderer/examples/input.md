# Renderer 输入示例

片段在引擎启动后执行。

## 2D 相机与精灵

```cpp
#include "boo.h"
#include "core/scene/node-2d.h"
#include "core/renderer/camera.h"
#include "core/renderer/ui/ui-sprite.h"
#include "core/renderer/ui/ui-bmfont-text.h"

void createUI(Boo::Node2D* root) {
    auto* cameraNode = new Boo::Node2D("Camera2D");
    root->addChild(cameraNode);
    auto* camera = dynamic_cast<Boo::Camera*>(cameraNode->addComponent("Camera"));
    camera->addGroupID(Boo::ENodeGroup::Node2D);
    camera->setProjection(Boo::ECameraProjection::Ortho);
    camera->setPriority(100);
    auto* icon = new Boo::Node2D("ExampleImage");
    icon->setSize(40, 41);
    root->addChild(icon);
    auto* sprite = dynamic_cast<Boo::UISprite*>(icon->addComponent("UISprite"));
    sprite->setMaterial(Boo::AssetBuiltinMaterial::UI);
    sprite->setSizeMode(Boo::ESizeMode::Custom);
    sprite->setTextureAsync("textures/example.png");
    // 图集版本：sprite->setAtlasFrameAsync("textures/example.atlas", "example-frame.png");
    // 淡出：sprite->setAlpha(0.5f)，文字也支持 setAlpha。
}
```

## 3D 相机

```cpp
#include "core/scene/node-3d.h"
#include "core/renderer/camera.h"

void createCamera3D(Boo::Node* parent) {
    auto* cameraNode = new Boo::Node3D("Camera3D");
    cameraNode->setPosition(0, 5, 10);
    cameraNode->setEulerAngles(-20, 0, 0);
    parent->addChild(cameraNode);
    auto* camera = dynamic_cast<Boo::Camera*>(cameraNode->addComponent("Camera"));
    if (camera) {
        camera->addGroupID(Boo::ENodeGroup::Node3D);
        camera->setProjection(Boo::ECameraProjection::Perspective);
        camera->setPriority(0);
    }
}
```

## 拖尾

```cpp
#include "core/scene/node-2d.h"
#include "core/renderer/ui/ui-trail.h"

void addTrail(Boo::Node2D* root) {
    auto* node = new Boo::Node2D("Trail");
    root->addChild(node);
    auto* trail = dynamic_cast<Boo::UITrail*>(node->addComponent("UITrail"));
    if (!trail) return;
    trail->setWidth(12);
    trail->setLifeTime(0.4f);
    trail->play();
    // 后续帧移动 node；一次性移动不会形成持续轨迹。
}
```
