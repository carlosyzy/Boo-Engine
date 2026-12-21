# Util 输出说明

- `getInt` 等读取接口在键存在时返回存储值，键缺失时写入并返回默认值。
- `has*` 返回键是否存在；`remove*` 删除键；`clear()` 清空全部缓存。
- `nowTime()` 返回 `long long` 类型的纪元毫秒；`getYear()` 等返回本地时间的对应字段，`getUTC*` 返回 UTC 时间字段。
- `getMillisecond(2026, 1, 1, 0, 0, 0)` 返回本地时间 2026-01-01 00:00:00 对应的纪元毫秒；`getUTCMillisecond` 按 UTC 计算。
- `Boo::emptyJson` 是空对象，可直接赋值后添加字段。
- `readJsonFromText` 返回解析后的 `json`；`readTextFile` 返回文件全部文本。
- `utf8_to_wstring` / `wstring_to_utf8` 返回转换后的字符串，内容不变。
- `generateUUID()` 返回 UUID 字符串。
