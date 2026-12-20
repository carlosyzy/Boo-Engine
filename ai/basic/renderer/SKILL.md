---
name: renderer
description: 配置相机和 MeshRenderer 3D 网格渲染，使用 UI 精灵、图集帧、位图文字、遮罩、粒子与拖尾渲染组件。
---

# Renderer

## 相机

2D 场景先创建 Camera：`addComponent("Camera")` 后设置 `addGroupID(ENodeGroup::Node2D)`、`setProjection(ECameraProjection::Ortho)`、`setPriority(100)`。3D 场景使用 `ENodeGroup::Node3D` 与 `ECameraProjection::Perspective`；混合场景创建两个相机，3D 相机用较低优先级（如 0），UI 相机用较高优先级（如 100）。

## 渲染组件

| 组件 | 用途 | 头文件 |
|---|---|---|
| [MeshRenderer](resources/mesh-renderer.md) | 绘制单个网格及其子网格，完整模型用 [GLBModel](../components/resources/glb-model.md) | `core/renderer/3d/mesh-renderer.h` |
| `UISprite` | 显示单张纹理或图集帧 | `core/renderer/ui/ui-sprite.h` |
| `UIBMFontText` | 显示位图文字 | `core/renderer/ui/ui-bmfont-text.h` |
| `UIMask` | 裁剪子节点内容 | `core/renderer/ui/ui-mask.h` |
| `UIParticle` | 粒子效果 | `core/renderer/ui/ui-particle.h` |
| `UITrail` | 拖尾 | `core/renderer/ui/ui-trail.h` |

- `UISprite`：静态 UI 用 `Node2D::setSize` 配合 `setSizeMode(Custom)`；`setTexture` / `setTextureAsync` 设置纹理，`setAtlasFrame` / `setAtlasFrameAsync` 设置图集帧。
- `UIBMFontText`：`setBMFont` 设置字库，`setText` 设置 UTF-8 字符串或 `wstring`，`setSize` 设置字号，`setLineHeight` 设置行高。
- `UIMask`：裁剪子节点内容，挂在需要裁剪区域的节点上。
- `UIParticle`：设置发射参数、颜色渐变与贴图，`setSpaceNode` 指定空间节点。
- `UITrail`：先配置 `setWidth`、`setLifeTime`、`setColor`，再 `play()`，详见 [拖尾](resources/trail.md)。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：各渲染组件的声明与源码位置。
- [ui-sprite.h](../../../engine/core/renderer/ui/ui-sprite.h)
- [ui-bmfont-text.h](../../../engine/core/renderer/ui/ui-bmfont-text.h)
- [ui-mask.h](../../../engine/core/renderer/ui/ui-mask.h)
- [ui-particle.h](../../../engine/core/renderer/ui/ui-particle.h)
- [mesh-renderer.h](../../../engine/core/renderer/3d/mesh-renderer.h)
- [ui-trail.h](../../../engine/core/renderer/ui/ui-trail.h)
- [踩坑记录](resources/pitfalls.md)：相机、材质顺序与当前能力边界。
- [拖尾](resources/trail.md)：UITrail 的采样与播放规则。
- [材质](../graphics/SKILL.md)：自定义 `.mtl` 与着色器。

3D 使用 MeshRenderer 和 [SkinnedMeshRenderer](resources/skinned-mesh-renderer.md)，节点姿态播放见 [Animation](../animation/SKILL.md)。