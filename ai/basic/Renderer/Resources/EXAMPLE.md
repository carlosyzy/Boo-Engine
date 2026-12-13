# Renderer 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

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
    // 淡出：sprite->setAlpha(0.5f)，文字也支持setAlpha。
}
```
