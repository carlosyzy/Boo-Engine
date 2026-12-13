---
name: renderer
description: 配置相机、UI 精灵、图集、位图文字、遮罩和粒子。
---

# Renderer

2D 场景先创建 Camera，设置 `addGroupID(ENodeGroup::Node2D)`、`setProjection(ECameraProjection::Ortho)`、`setPriority(100)`。优先级越小越先渲染。
静态 UI 用 Node2D::setSize 和 UISprite::setSizeMode(Custom)；Raw 会取图片原始尺寸，需要保持比例的动态图像可按原图比例缩放。
先设置材质（例如内置 `Boo::AssetBuiltinMaterial::UI`），再设置纹理。`setTexture` 同步取得资源，`setTextureAsync` 分帧取得资源；图集对应 setAtlasFrame/setAtlasFrameAsync。
UISprite、UIBMFontText 均支持 setAlpha；文字可用 UTF-8 string、wstring、wchar_t*，用 setBMFont 设置字库，setSize 设置字号，setLineHeight 设置行高。字库路径由调用方提供。
UIMask 用于裁剪子节点内容，不是弹窗的黑色遮罩图片。UIParticle 可指定发射参数、颜色渐变、贴图及 setSpaceNode；空间节点改变粒子坐标变换。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
