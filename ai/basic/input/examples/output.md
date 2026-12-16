# Input 输出说明

- `onNodeTouchStart` 返回监听 ID，鼠标左键按下且点在节点上时回调被调用，`isIn` 表示触摸点是否在节点区域内。
- 只注册 `onNodeTouchStart` 不会报错，未注册的移动和抬起阶段不触发。
- 第四个参数为 `true` 时，本节点的按下回调执行完后停止分发，下层节点收不到这次触摸的按下、移动和抬起。
- `offNodeTouch(node, id)` 之后该监听不再触发。
- 挂载 `UIInputEventIntercept` 的节点在启用期间拦截触摸，不再传递给下层节点。
