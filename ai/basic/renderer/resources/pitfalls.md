# Renderer 踩坑记录

## 相机

- 相机通过 `setProjection`、`addGroupID` 和 `setPriority` 配置；不要沿用旧版 `setIsOnScreen`、`setDepth`、`setPerspective` 调用。
- 优先级越小越先渲染。混合场景中 3D 相机用较低优先级（如 0），2D UI 相机用较高优先级（如 100）以覆盖在 3D 场景之上。

| 场景维度 | 相机配置 |
|---|---|
| 2D | 一个 2D 相机：`Node2D` 组 + `Ortho` |
| 3D | 一个 3D 相机：`Node3D` 组 + `Perspective` |
| 混合 | 两个相机，3D 相机优先级低于 UI 相机 |

## UISprite

- `Raw` 模式会取图片原始尺寸；需要保持比例的动态图像可按原图比例缩放，静态 UI 用 `Node2D::setSize` 配合 `setSizeMode(Custom)`。
- UISprite 构造时已克隆默认 UI 材质；需要替换时先设置材质，再设置纹理。
- `setTexture` 同步取得资源，`setTextureAsync` 分帧取得资源；图集对应 `setAtlasFrame` / `setAtlasFrameAsync`。
- 当前 UISprite 只支持图集的第一张纹理。

## 位图文字

- 文字支持 UTF-8 `string`、`wstring`、`wchar_t*` 三种输入。
- 字库路径由调用方提供，字库制作见 [BMFont](../../../tool/bm-font/SKILL.md)。

## 遮罩

- `UIMask` 用于裁剪子节点内容，不是弹窗的黑色遮罩图片。弹窗遮罩请添加 `UIInputEventIntercept`，见 [Components](../../components/SKILL.md)。

## 当前能力边界

- `MeshRenderer`、`SkyComponent` 当前头文件整体注释，`ModelComponent` 同样停用，GLB 创建返回 `nullptr`；不要生成可运行的 3D 模型加载示例。
- `Node3D`、透视相机存在不代表模型渲染链路已恢复。
