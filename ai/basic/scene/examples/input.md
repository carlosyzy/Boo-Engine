# Scene 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/scene/scene.h"
#include "core/scene/node-2d.h"

void createScene() {
    auto* scene = new Boo::Scene("Example");
    Boo::game->openScene(scene);
    auto* node = new Boo::Node2D("Content");
    node->setSize(720, 1280);
    node->setPosition(0, 0, 0);
    scene->getRoot2D()->addChild(node);
    // 有可视内容时，还需创建相机，见 Renderer 示例。
    const auto& pos = node->getPosition();
    node->setPosition(pos.getX(), pos.getY() + 10, pos.getZ());
    node->setActive(false);
}
```

按模板组织的场景类见 [场景头文件模板](../templates/scene.h)。
