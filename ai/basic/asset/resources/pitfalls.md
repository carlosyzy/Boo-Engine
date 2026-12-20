# Asset 踩坑记录

## 路径与配置

- 资源路径相对项目 assets 子目录，不带 `assets/` 或 `engine/` 前缀；加载路径始终相对 assets 根目录。
- 项目根必须提供合法 `setting.json`，AssetManager 构造时直接解析，见 [Game 启动配置](../../game/resources/startup.md)。

## 格式支持

- vert/frag 虽识别扩展名，但创建函数返回 `nullptr`，应先离线编译为 SPIR-V，见 [GLSL to SPV](../../../tool/glsl-to-spv/SKILL.md)。
- 加载器识别 `.glb` 和 `.GLB`，不处理独立的 `.gltf`。检查类型转换结果、根节点子树和网格列表，避免直接访问空列表的首项。
- wav/ogg 当前未启用，不要按底层解码库能力推断加载器支持。

## 异步加载

- 异步接口在主线程分帧执行，不是后台线程；并发常量为 15，但循环在加载后以 `taskCount > maxConcurrency` 退出，实际最多尝试 16 项。大文件仍可能卡一帧。
- 多资源结果包含失败项 `nullptr`，返回顺序按完成顺序，不能按提交下标绑定资源。
- 进度表示已处理数量，而非成功数量。
- 提交前会去重，空批次由调用方直接推进。
- `removeAsyncLoadCall(taskID)` 只移除回调，不等于停止底层加载；引擎当前只对正数 ID 执行此清理。
- 对 UI 优先用 `UISprite::setTextureAsync`，该组件自行管理其请求回调。

## 未实现的接口

- `unloadAsset` 与 `setMaxLoadCount` 当前实现为空，不要据此承诺卸载资源或改变批量大小。
- `asyncLoadAssetDir` 当前仅返回 0，不加载也不回调；目录加载需调用方列举文件后提交。

## 图集

- `AtlasAsset` 支持帧原始画布、透明裁剪与旋转元数据；当前 UISprite 仅支持图集的第一张纹理。
- 图集描述格式见 [Atlas 工具](../../../tool/atlas/resources/format.md)。

## 管理器实例

- AssetManager 构造接收 `FileLoader*`，由 Game 初始化，不要自行替换全局实例。

## 内置资源路径

- `builtin::` 和 `private::` 开头的路径只查缓存，不触发文件加载；写错常量名不会报错，只会得到空指针。
