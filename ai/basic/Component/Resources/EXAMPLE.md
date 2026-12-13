# Component 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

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
// 添加方式为 node->addComponent("ExampleUI")。
```
