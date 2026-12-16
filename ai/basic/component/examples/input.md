# Component 输入示例

组件定义放在头文件中，片段在引擎启动后执行。

```cpp
#include "core/component/component.h"
#include "core/component/component-register.h"

class ExampleUI : public Boo::Component {
public:
    ExampleUI(std::string name, Boo::Node* node, std::string uuid = "")
        : Boo::Component(name, node, uuid) {
        _layer = Boo::EComponentLayer::Layer2D;
    }
    void OnAwake() override {}
    void OnEnable() override {}
    void Update(float deltaTime) override { (void)deltaTime; }
    void LateUpdate(float deltaTime) override { (void)deltaTime; }
    void OnDisable() override {}
    void OnDestroy() override {}
};
REGISTER_COMPONENT(ExampleUI, "示例UI组件")
```

挂载到节点：

```cpp
#include "boo.h"
#include "core/scene/node-2d.h"

void addExampleUI(Boo::Node2D* node) {
    auto* ui = dynamic_cast<ExampleUI*>(node->addComponent("ExampleUI"));
    (void)ui;
}
```

完整的 `.h` / `.cpp` 骨架见 [组件头文件模板](../templates/component.h) 与 [组件源文件模板](../templates/component.cpp)。
