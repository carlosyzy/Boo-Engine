---
name: components
description: 使用 engine/core/components 下的内置组件：UIButton、UISlider、UIInputEventIntercept、UIListView、UIListViewItem、EditorCamera 和 GLBModel（3D 模型显示）。
---

# Components

内置组件源码位于 `engine/core/components`，均在 `Boo` 命名空间，通过 `node->addComponent("注册名")` 挂载。

| 目录 | 组件 | 注册名 | 状态 | 用途 |
|---|---|---|---|---|
| `ui/` | UIButton | `UIButton` | 可用 | 按钮点击与按压反馈 |
| `ui/` | UISlider | `UISlider` | 可用 | 滑动条 |
| `ui/` | UIInputEventIntercept | `UIInputEventIntercept` | 可用 | 拦截触摸，用于弹窗遮罩 |
| `ui/ui-list-view/` | UIListView | `UIListView` | 可用 | 虚拟化列表 |
| `ui/ui-list-view/` | UIListViewItem | `UIListViewItem` | 可用 | 列表项，由列表自动补齐 |
| `tool/` | EditorCamera | `EditorCamera` | 可用 | 模拟编辑器相机，预览与视角切换 |
| `3d/` | GLBModel | `GLBModel` | 可用 | [显示 GLB 模型及其节点层级](resources/glb-model.md) |
| `tool/` | GroundGrid | `GroundGrid` | 停用 | 头文件整体注释 |

`Camera`、`MeshRenderer`、`UISprite`、`UIBMFontText`、`UIMask`、`UIParticle`、`UITrail` 也是内置组件，源码在 `core/renderer` 下，见 [Renderer](../renderer/SKILL.md)。

## UIButton

`setOnClickListener` 接收 `FNodeTouchEvent&`，抬起时触发。`setType(EUIButtonType::Scale / Image)` 选择按压反馈，配合 `setNormalScale` / `setPressedScale` 或 `setNormalTexture` / `setPressedTexture`。

## UISlider

默认纵向，滑块子节点名默认为 `bar`，可用 `setBarNode(childName)` 更换。`setDirection` 设置方向，`setOnProgressChanged` 监听拖动。

## UIInputEventIntercept

挂载后拦截节点触摸，启停时自动管理监听，用于阻止事件传递给下层节点。

## UIListView

列表虚拟化、工厂与索引复用见 [UIListView](resources/list-view.md)。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：各组件的声明与源码位置。
- [ui-slider.h](../../../engine/core/components/ui/ui-slider.h)
- [ui-input-event-intercept.h](../../../engine/core/components/ui/ui-input-event-intercept.h)
- [ui-list-view.h](../../../engine/core/components/ui/ui-list-view/ui-list-view.h)
- [ui-list-view-item.h](../../../engine/core/components/ui/ui-list-view/ui-list-view-item.h)
- [editor-camera.h](../../../engine/core/components/tool/editor-camera.h)
- [踩坑记录](resources/pitfalls.md)：点击时机、滑块回调与列表复用的易错点。

GLBModel 现在支持静态网格、蒙皮网格与动画片段注册，详见 [模型加载](resources/glb-model.md) 和 [Animation](../animation/SKILL.md)。