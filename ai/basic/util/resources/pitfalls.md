# Util 踩坑记录

## LocalUtil

- 键缺失时读取接口会保存并返回默认值；已存在但类型不符的键可能抛异常，读取前可用 `has*` 确认类型。
- 缓存文件位置由平台管理，`Game` 在平台初始化时调用 `LocalUtil::init`，业务不要自行指定路径。
- 引擎不规定具体的缓存键或命名规则，由项目自行约定。

## TimeUtil

- `nowTime()` 返回 `long long` 纪元毫秒；字符串持久化后参与计算前要严格转换，不要截断成 32 位 `int`。
- 本地日期接口与 UTC 接口语义不同，按需选择，不要混用。

## JsonUtil

- `json` 类型别名定义在全局命名空间，`emptyJson` 在 `Boo` 命名空间下。
- `AssetManager::getSetting()` 返回 `setting.json` 的内容，缺省字段需自行判断，见 [Game 启动配置](../../game/resources/startup.md)。

## FileUtil

- 路径使用运行时所在平台的文件系统路径，不走 AssetManager 的资源缓存。
- 读写失败时按接口返回值判断，不要假设文件一定存在。

## SDFUtil

- `generateSDF(pixels, width, height)` 面向离线纹理生成，尺寸需与像素数据一致。
