# Asset 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/asset/texture-asset.h"
#include "core/asset/json-asset.h"
#include "core/asset/atlas-asset.h"

auto* image = dynamic_cast<Boo::TextureAsset*>(
    Boo::assetManager->getAsset("textures/example.png", true));
auto* config = dynamic_cast<Boo::JsonAsset*>(
    Boo::assetManager->getAsset("data/example.json", true));
auto* atlas = dynamic_cast<Boo::AtlasAsset*>(
    Boo::assetManager->getAsset("textures/example.atlas", true));
```

自行提交异步请求时保存任务 ID，销毁时移除回调：

```cpp
int taskID = Boo::assetManager->asyncLoadAsset("textures/example.png",
    [](Boo::Asset* asset) { (void)asset; });
// 所属组件销毁时：Boo::assetManager->removeAsyncLoadCall(taskID);
```
