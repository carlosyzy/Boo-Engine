# LocalUtil与TimeUtil示例

```cpp
#include "core/util/local-util.h"
#include "core/util/time-util.h"

const int value = Boo::LocalUtil::getInt("example_value", 0);
const bool enabled = Boo::LocalUtil::getBool("example_enabled", true);
const float ratio = Boo::LocalUtil::getFloat("example_ratio", 0.5f);
const std::string label = Boo::LocalUtil::getString("example_label", "default");
Boo::LocalUtil::setInt("example_value", value + 1);
const long long now = Boo::TimeUtil::nowTime();
Boo::LocalUtil::setString("example_timestamp", std::to_string(now));
const std::string saved = Boo::LocalUtil::getString("example_timestamp", std::to_string(now));
// 需要参与时间计算时，严格转换字符串并处理无效值。
```
