# Scene 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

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
    // 有可视内容时，还需创建相机，见Renderer示例。
    const auto& pos = node->getPosition();
    node->setPosition(pos.getX(), pos.getY() + 10, pos.getZ());
    node->setActive(false);
}
```

## 禁止的反例

```cpp
// 禁止：继承 Scene / Node / Node2D / Node3D
class MyScene : public Boo::Scene {};   // ✗ 不可继承
class MyNode : public Boo::Node2D {};  // ✗ 不可继承
class MyNode3 : public Boo::Node3D {}; // ✗ 不可继承

// 正确：场景与节点直接实例化，自定义行为写成 Component 挂载
```
