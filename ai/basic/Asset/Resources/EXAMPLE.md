# Asset 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

```cpp
#include "boo.h"
#include "core/asset/texture-asset.h"
#include "core/asset/json-asset.h"

auto* image = dynamic_cast<Boo::TextureAsset*>(
    Boo::assetManager->getAsset("textures/example.png", true));
auto* config = dynamic_cast<Boo::JsonAsset*>(
    Boo::assetManager->getAsset("data/example.json", true));
// 自行提交异步请求时保存任务ID，销毁时removeAsyncLoadCall。
// 对UI优先用UISprite::setTextureAsync；该组件自行管理其请求回调。
```
