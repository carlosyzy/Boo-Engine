# Boo 使用示例

片段在引擎启动后执行；组件注册示例放在头文件中。

```cpp
#include "boo.h"
#include "core/screen/screen.h"

const int designWidth = Boo::screen->getDesignWidth();
const int designHeight = Boo::screen->getDesignHeight();
Boo::screen->setDesignFitMode(Boo::UIDesignFitMode::Width);
```
