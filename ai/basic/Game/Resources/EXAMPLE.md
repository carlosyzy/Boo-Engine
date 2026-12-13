# Game 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

```cpp
#include "boo.h"
#include "core/scene/scene.h"

void openExampleScene() {
    auto* scene = new Boo::Scene("ExampleScene");
    Boo::game->openScene(scene);
    auto* root = scene->getRoot2D();
    (void)root;
}

// 组件成员中保存返回ID；OnDestroy中取消，避免悬空this。
// timerId = Boo::schedulerManager->schedule([this]() { refresh(); }, 1.0f);
// Boo::schedulerManager->unschedule(timerId);
// 单次调用：scheduleOnce(callback, seconds)。
```
