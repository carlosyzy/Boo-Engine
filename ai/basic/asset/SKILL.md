---
name: asset
description: 加载 GLB 模型、纹理、图集、JSON、位图字体、音频、着色器和材质资源，并管理同步与分帧异步回调。
---

# Asset

资源通过 `Boo::assetManager` 加载，路径相对项目 assets 目录，如 `textures/example.png`，不带 `assets` 或 `engine` 前缀。

## 同步加载

```cpp
// 只查缓存
auto* cached = Boo::assetManager->getAsset("textures/example.png");
// 缓存未命中时同步加载
auto* asset = Boo::assetManager->getAsset("textures/example.png", true);
// 等价写法
auto* same = Boo::assetManager->loadAsset("textures/example.png");
```

返回 `Asset*`，用 `dynamic_cast` 转成具体类型。

## 分帧异步加载

`asyncLoadAsset(path, callback)` 加载单个资源，`asyncLoadAssets(paths, complete)` 或 `asyncLoadAssets(paths, progress, complete)` 加载一批资源，返回任务 ID。任务结束前组件销毁或切换请求时，调用 `removeAsyncLoadCall(taskID)` 移除回调。

UI 精灵优先使用 `UISprite::setTextureAsync` / `setAtlasFrameAsync`，由组件自行管理回调，见 [Renderer](../renderer/SKILL.md)。

## 资源类型

按文件扩展名分发，扩展名大小写不敏感：

| 扩展名 | 资源类型 | 状态 | 说明 |
|---|---|---|---|
| png / jpg / jpeg | `TextureAsset` | 可用 | |
| atlas | `AtlasAsset` | 可用 | 图集描述，格式见 [Atlas 工具](../../tool/atlas/resources/format.md) |
| json | `JsonAsset` | 可用 | |
| fnt | `BMFontAsset` | 可用 | 制作见 [BMFont 工具](../../tool/bm-font/SKILL.md) |
| mp3 | `AudioAsset` | 可用 | wav / ogg 未启用 |
| spv | `ShaderAsset` | 可用 | 离线编译产物 |
| mtl | `MaterialAsset` | 可用 | 声明见 [Material](../graphics/SKILL.md) |
| vert / frag | — | 不可用 | 识别扩展名但创建返回空，先编译为 `.spv` |
| glb | `GLBAsset` | 可用 | [读取节点、网格、纹理和材质](resources/glb-asset.md) |

`MeshAsset` 不按扩展名加载，可从 GLB 取得，也可由引擎创建。显示整个模型见 [GLBModel](../components/resources/glb-model.md)。

## 内置资源

路径以 `builtin::` 开头的是引擎内置资源，启动时已放入缓存，直接 `getAsset` 即可，常量定义在 `core/asset/asset-manager.h`：

| 命名空间 | 内容 |
|---|---|
| `AssetBuiltinTexture` | `Alpha`、`Default`、`Splash`、`Particle` |
| `AssetBuiltinShader` | `UIVert`、`UIFrag`、`UIMaskVert`、`UIMaskFrag`、`UITrailVert`、`UITrailFrag`、`UnlitVert`、`UnlitFrag` |
| `AssetBuiltinMaterial` | `UI`、`UIMaskAdd`、`UIMaskSub`、`UITrail`、`Unlit` |
| `AssetBuiltinMesh` | `UI` |
| `AssetBuiltinFont` | `Font` |

以 `private::` 开头的路径同样不触发文件加载。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：AssetManager 的声明与源码位置。
- [asset.h](../../../engine/core/asset/asset.h)：资源基类与 `EAssetType`。
- [texture-asset.h](../../../engine/core/asset/texture-asset.h)
- [atlas-asset.h](../../../engine/core/asset/atlas-asset.h)
- [json-asset.h](../../../engine/core/asset/json-asset.h)
- [bmfont-asset.h](../../../engine/core/asset/bmfont-asset.h)
- [audio-asset.h](../../../engine/core/asset/audio-asset.h)
- [shader-asset.h](../../../engine/core/asset/shader-asset.h)
- [glb-asset.h](../../../engine/core/asset/glb-asset.h)
- [mesh-asset.h](../../../engine/core/asset/mesh-asset.h)
- [踩坑记录](resources/pitfalls.md)：路径、异步批次与未实现的接口。

GLBAsset 还提供 getSkeletonAssets()、getAnimationAssets()，分别保存骨架与动画片段；播放见 [Animation](../animation/SKILL.md)。