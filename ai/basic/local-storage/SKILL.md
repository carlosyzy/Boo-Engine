---
name: local-storage
description: 使用Boo引擎LocalUtil读写本地缓存，使用TimeUtil获取纪元毫秒、本地日期与UTC时间。
---

# 本地缓存与时间

读取使用getInt/getString/getBool/getFloat，写入使用对应set方法。键缺失时get写入并返回默认值；已有错误类型可能抛异常。
缓存文件位置由平台管理。LocalUtil还提供has、remove与clear接口，见API。
TimeUtil::nowTime使用system_clock返回纪元毫秒，类型为long long。字符串持久化后需严格转换，不要截断成32位int。
本地日期接口与UTC接口分开，调用方选择相应语义。引擎不规定具体缓存键或业务计时规则。

- [API](resources/api.md)
- [示例](resources/example.md)
