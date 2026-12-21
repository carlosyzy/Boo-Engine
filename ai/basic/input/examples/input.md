# Input 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/scene/node-2d.h"

uint64_t listenTouch(Boo::Node2D* node, Boo::Component* owner) {
    return Boo::input->onNodeTouchStart(node,
        [](Boo::FNodeTouchEvent& event) { (void)event.isIn; }, owner, true);
}

void stopTouch(Boo::Node2D* node, uint64_t id) {
    Boo::input->offNodeTouch(node, id);
}

uint64_t listenScroll(Boo::Component* owner) {
    return Boo::input->onTouchpadScroll(
        [](Boo::FInputScrollEvent& event) { (void)event.offsetY; });
}
```

弹窗背景拦截下层触摸：

```cpp
#include "core/components/ui/ui-input-event-intercept.h"
// mask->addComponent("UIInputEventIntercept");
```
