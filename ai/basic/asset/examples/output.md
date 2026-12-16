# Asset 输出说明

- `getAsset(path, true)` 与 `loadAsset(path)` 同步完成加载并返回 `Asset*`；路径为空时返回 `nullptr`，使用前检查转换结果。
- `getAsset(path)` 只查缓存，未命中返回空。
- `asyncLoadAsset` 返回任务 ID；回调在主线程分帧执行时收到加载结果，失败项为 `nullptr`。
- `asyncLoadAssets` 的完成回调收到与提交数量一致的 `std::vector<Asset*>`，顺序按完成顺序而非提交顺序；进度回调收到 `(已处理数量, 总数)`。
- 图集资源返回 `AtlasAsset*`，可通过 `getTextureAsset()` 取得纹理、`getAtlasFrame(frameName)` 取得帧数据。
