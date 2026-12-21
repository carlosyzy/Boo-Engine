---
name: util
description: 使用 engine/core/util 下的工具类：LocalUtil 本地缓存、TimeUtil 时间、JsonUtil、FileUtil 文件与 JSON 读写、FmtUtil 字符串转换、UuidUtil、SdfUtil。
---

# Util

工具类位于 `engine/core/util`，均在 `Boo` 命名空间，全部为静态方法，直接 `Boo::类名::方法` 调用。

| 类 | 头文件 | 用途 |
|---|---|---|
| `LocalUtil` | `core/util/local-util.h` | 键值型本地缓存，支持 int/string/bool/float |
| `TimeUtil` | `core/util/time-util.h` | 纪元毫秒、本地日期与 UTC 时间 |
| `JsonUtil` | `core/util/json-util.h` | 引入 nlohmann/json，提供 `json` 类型别名与 `Boo::emptyJson` |
| `FileUtil` | `core/util/file-util.h` | 文本/JSON 读写、文件复制与删除、图集导出 |
| `FmtUtil` | `core/util/fmt-util.h` | UTF-8 字符串与 `std::wstring` 互转 |
| `UuidUtil` | `core/util/uuid-util.h` | 生成 UUID 字符串 |
| `SDFUtil` | `core/util/sdf-util.h` | 由灰度像素生成 SDF 纹理数据 |

## LocalUtil

读取使用 `getInt` / `getString` / `getBool` / `getFloat`，写入使用对应的 `set` 方法；另有 `has` / `remove` 系列和 `clear()`。缓存根目录由 `Game` 在平台初始化时通过 `LocalUtil::init(path)` 设置。

## TimeUtil

`nowTime()` 返回纪元毫秒（`long long`）。本地时间用 `getYear` / `getMonth` / `getDay` / `getHour` / `getMinute` / `getSecond` / `getMillisecond`，UTC 时间用对应的 `getUTC*` 系列；`getMillisecond(...)` 与 `getUTCMillisecond(...)` 按给定年月日时分秒换算成时间戳。

## JsonUtil

`json` 是 `nlohmann::json` 的别名，`Boo::emptyJson` 是一个空对象，用作缺失配置的默认值。`AssetManager::getSetting()` 返回的 `const json&` 可直接用 `json` 接口读取。

## FileUtil

`readTextFile` / `readJsonFromText` / `readJsonFromBinary` 读取，`saveJsonToText` / `saveJsonToBinary` 写入；`copyFile`、`removeFile` 操作文件；`saveAtlasAsPGM` / `saveAtlasAsPNG` 导出像素数据。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：各工具类的声明与源码位置。
- [time-util.h](../../../engine/core/util/time-util.h)
- [json-util.h](../../../engine/core/util/json-util.h)
- [file-util.h](../../../engine/core/util/file-util.h)
- [fmt-util.h](../../../engine/core/util/fmt-util.h)
- [uuid-util.h](../../../engine/core/util/uuid-util.h)
- [sdf-util.h](../../../engine/core/util/sdf-util.h)
- [xlm-util.h](../../../engine/core/util/xlm-util.h)
- [踩坑记录](resources/pitfalls.md)：缓存类型、时间戳精度与 JSON 默认值。
