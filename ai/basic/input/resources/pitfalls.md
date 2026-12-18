# Input 踩坑记录

## 节点触摸

- 三个阶段可以只注册其中一部分。只注册按下不会报错；只注册移动或抬起时，按下时点在该节点上才会触发。
- 回调里不能保存传入的 `FNodeTouchEvent&`，它只在回调执行期间有效，需要保留时自己拷贝一份。
- `FNodeTouchEvent` 没有 `id` 和 `isIntercept` 字段，在回调里给它们赋值会编译失败。
- 在按下回调里注册移动或抬起，本次触摸就可以收到。
- `target` 参数可以传 `nullptr`，引擎当前不使用它；组件内注册时约定传 `this`。

## 拦截

- `isIntercept` 只在注册时生效，之后不能修改。
- 拦截对注册顺序有要求：设为 `true` 的节点必须排在被拦截的节点前面，也就是显示在它们上层。
- 只在按下阶段拦截时，下层节点的移动和抬起也不会触发，因为它们在按下时没有被记为触摸中。
- 需要拦截整块区域时，弹窗遮罩添加 `UIInputEventIntercept` 组件，而不是用一张黑色图片；详见 [Components 踩坑记录](../../components/resources/pitfalls.md)。

## 注销

- 在 `OnDisable` / `OnDestroy` 中用 `offNodeTouch(node, id)` 注销节点触摸。节点销毁时引擎不会自动清理它的监听。
- 同一节点上有多个组件注册时，各自只注销自己的 id，不要调用 `offAllNodeTouch`，它会清掉这个节点上的全部监听。
- 不要用 `offMouse` 代替 `offNodeTouch`，两者管理的监听不同。
- 滚轮监听用 `offMouseScroll` / `offTouchpadScroll` 注销。

## 鼠标与滚轮

- `onMouseDown` / `onMouseUp` / `onMouseMove` 注册后回调不会被触发，鼠标按下、移动和抬起目前只通过节点触摸分发。
- 滚轮字段是 `offsetX` / `offsetY`，接口名是 `onTouchpadScroll` / `offTouchpadScroll`。
