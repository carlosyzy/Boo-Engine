# Util 输入示例

片段在引擎启动后执行。

```cpp
#include "core/util/local-util.h"
#include "core/util/time-util.h"
#include "core/util/json-util.h"
#include "core/util/file-util.h"
#include "core/util/fmt-util.h"
#include "core/util/uuid-util.h"

// LocalUtil
const int value = Boo::LocalUtil::getInt("example_value", 0);
const bool enabled = Boo::LocalUtil::getBool("example_enabled", true);
const float ratio = Boo::LocalUtil::getFloat("example_ratio", 0.5f);
const std::string label = Boo::LocalUtil::getString("example_label", "default");
Boo::LocalUtil::setInt("example_value", value + 1);
if (Boo::LocalUtil::hasString("example_label")) {
    Boo::LocalUtil::removeString("example_label");
}

// TimeUtil
const long long now = Boo::TimeUtil::nowTime();
const int year = Boo::TimeUtil::getYear();
const long long stamp = Boo::TimeUtil::getMillisecond(2026, 1, 1, 0, 0, 0);
Boo::LocalUtil::setString("example_timestamp", std::to_string(now));
// 需要参与时间计算时，严格转换字符串并处理无效值。

// JsonUtil
Boo::json data = Boo::emptyJson;
data["count"] = 1;
const json& setting = Boo::assetManager->getSetting();

// FileUtil
Boo::json config = Boo::FileUtil::readJsonFromText("data/example.json");
Boo::FileUtil::saveJsonToText("data/example.json", config);
const std::string text = Boo::FileUtil::readTextFile("data/example.txt");

// FmtUtil
const std::wstring wide = Boo::FmtUtil::utf8_to_wstring("文本");
const std::string utf8 = Boo::FmtUtil::wstring_to_utf8(wide);

// UuidUtil
const std::string uuid = Boo::UuidUtil::generateUUID();
```
