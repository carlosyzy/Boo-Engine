# Boo 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/screen/screen.h"

const int designWidth = Boo::screen->getDesignWidth();
const int designHeight = Boo::screen->getDesignHeight();
Boo::screen->setDesignFitMode(Boo::UIDesignFitMode::Width);
```

引用其他全局模块时，再引入对应类型头文件，例如 `core/scene/scene.h`（`game`）、`core/asset/asset-manager.h`（`assetManager`）。
