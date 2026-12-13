---
name: asset
description: 加载纹理、图集、JSON、位图字体、音频和 GLB 资源并管理异步回调。
---

# Asset

资源路径相对 assets 根目录，如 `textures/example.png`，不带 assets 或 engine 前缀。
支持 png/jpg/jpeg、vert/frag、mtl、glb、fnt、mp3/wav/ogg、json、atlas。GLB 类型为 `GLBAsset`。
`getAsset(path)` 只查缓存；`getAsset(path, true)` 和 `loadAsset(path)` 可同步加载。异步接口在主线程分帧执行，每帧最多处理15项，并非后台线程；大文件仍可能卡一帧。
多资源结果包含失败项 nullptr，返回顺序按完成顺序，不能按提交下标绑定资源；进度表示已处理数量而非成功数量。提交前去重，空批次由调用方直接推进。
任务结束前组件销毁或切换请求，要 `removeAsyncLoadCall(taskID)` 移除回调；这不等于停止底层加载。引擎当前只对正数ID执行此清理。
`unloadAsset` 与 `setMaxLoadCount` 当前实现为空，不要据此承诺卸载资源或改变批量大小。路径根由平台负责，业务无需设置。
图集使用 `AtlasAsset`，支持帧原始画布、透明裁剪与旋转元数据；当前 UISprite 仅支持图集第一张纹理。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
