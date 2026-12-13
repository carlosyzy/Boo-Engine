---
name: input
description: 处理鼠标、滚轮、节点触摸和 UI 输入拦截。
---

# Input

通过 `Boo::input` 注册输入。节点触摸签名包含必传 `Component* target`，随后是 `bool isIntercept = false`；拦截参数为 true 时阻止下层响应。
节点回调类型为 `FNodeTouchEvent&`：x/y 是节点局部坐标，worldX/worldY 是 UI 世界坐标，viewX/viewY 是视图坐标，isIn 表示是否位于区域内。
滚轮字段是 offsetX/offsetY，接口名为 onTouchpadScroll/offTouchpadScroll。
在 OnDisable/OnDestroy 中注销节点触摸：`offNodeTouch(node, id)`；不要用 offMouse 代替。
弹窗遮罩添加 `UIInputEventIntercept`，头文件为 `core/components/ui/ui-input-event-intercept.h`。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
