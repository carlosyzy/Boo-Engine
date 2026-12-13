# Input 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

```cpp
#include "boo.h"
#include "core/scene/node-2d.h"
#include "core/components/ui/ui-input-event-intercept.h"

uint64_t listenTouch(Boo::Node2D* node, Boo::Component* owner) {
    return Boo::input->onNodeTouchStart(node,
        [](Boo::FNodeTouchEvent& event) { (void)event.isIn; }, owner, true);
}
void stopTouch(Boo::Node2D* node, uint64_t id) {
    Boo::input->offNodeTouch(node, id);
}
// 弹窗背景：mask->addComponent("UIInputEventIntercept");
```
