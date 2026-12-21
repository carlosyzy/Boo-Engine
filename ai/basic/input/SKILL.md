---
name: input
description: 处理鼠标、滚轮、节点触摸与输入拦截。
---

# Input

通过 `Boo::input` 注册输入，头文件 `core/input/input.h`，事件结构定义在 `core/input/input-type.h`。

## 节点触摸

```cpp
uint64_t onNodeTouchStart(Node2D* node, std::function<void(FNodeTouchEvent&)> func, Component* target, bool isIntercept = false);
// onNodeTouchMove / onNodeTouchEnd 参数相同
void offNodeTouch(Node2D* node, uint64_t id);
void offAllNodeTouch(Node2D* node);
```

三个阶段按需注册，互不依赖：

- **按下**：鼠标左键按下时，点在节点上即触发。
- **移动、抬起**：只要按下时点在该节点上就会触发，没有注册按下回调也可以。
- 同一节点的同一阶段可以注册多个回调，按注册顺序依次执行。

回调收到 `FNodeTouchEvent&`：

| 字段 | 含义 |
|---|---|
| `x` / `y` | 节点局部坐标 |
| `worldX` / `worldY` | UI 世界坐标 |
| `isIn` | 当前触摸点是否位于节点区域内 |

## 拦截

`isIntercept` 在注册时确定，之后不能在回调里修改，回调里也没有可写的拦截字段。

- 默认 `false`，下层节点照常响应。
- 设为 `true` 后，本节点处理完该阶段就停止分发，排在后面的下层节点不会处理这个阶段，也收不到后续的移动和抬起。
- 拦截只在节点之间生效，同一节点上的其他回调不会被拦截。
- 三个阶段各自使用自己的 `isIntercept`。

## 鼠标与滚轮

滚轮使用 `onTouchpadScroll` / `offTouchpadScroll`，事件字段为 `offsetX` / `offsetY`；鼠标滚轮使用 `onMouseScroll` / `offMouseScroll`。

`onMouseDown` / `onMouseUp` / `onMouseMove` 接收 `FInputMouseEvent&`，用 `offMouse(id)` 注销。这三个接口可以注册，但当前版本注册的回调不会被触发。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：Input 的声明与源码位置。
- [input-type.h](../../../engine/core/input/input-type.h)：事件结构定义，说明见 [事件结构](resources/input-type.md)。
- [踩坑记录](resources/pitfalls.md)：注销方式、回调引用的有效期与拦截规则。
- [Components](../components/SKILL.md)：`UIInputEventIntercept` 组件，用于弹窗遮罩拦截。
