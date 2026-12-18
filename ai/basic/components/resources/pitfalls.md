# Components 踩坑记录

## UIButton

- `setOnClickListener` 在抬起时触发，不是按下时。
- 支持的反馈类型为 `Scale` 和 `Image`；静态布局仍用节点 `setSize`。

## UISlider

- 默认纵向，滑块子节点名默认为 `bar`。
- `setProgress` 会钳制到 0..1，且不触发回调；用户拖动才触发 `setOnProgressChanged`。

## UIInputEventIntercept

- 用于弹窗遮罩，不要用一张黑色图片代替；拦截的是节点触摸，启停时自动管理监听。
- 输入注册与注销的通用规则见 [Input 踩坑记录](../../input/resources/pitfalls.md)。

## UIListView

- 先设置根 Node2D 的尺寸，再挂载组件。
- 当前实现会自动补 `scrollBar`、`bar`、`content` 子节点，并给 `content` 添加 `UIMask`；触摸实际监听 `content`。头文件提及的 event 同级节点已不是实现契约。
- 已有子节点会保留尺寸与位置；自动补齐不等于自动完成滚动条视觉或拖动联动。
- 先注册激活/失活回调和工厂，再 `initListView(count, startIndex)`。工厂每次返回新的 Node2D，并显式设置正数尺寸。
- 默认垂直、从上到下；`setLayout(EUIListViewLayout::Horizontal)` 改为从左到右。固定间距 2，没有公开的间距 setter。
- 激活/失活回调描述视口相交状态，用于数据绑定，不是点击回调；点击另用 `UIButton` 或 Input。
- 列表复用节点并更新 `getIndex()`。点击时从 `UIListViewItem` 读取当前索引，不能把创建时的索引永久捕获到监听中。
- 不可见时只保存初始化与布局请求，`OnEnable` 时补建和排布。
- 拖动移动的是 item 而不是 `content`；当前没有惯性/回弹和完整越界处理，不要承诺无限循环数据。
- 异步绑定需要校验回调到达时 item 的索引，防止复用后显示旧数据。

## EditorCamera

- 仍有有效实现，但应先核对相机、输入及目标平台支持，再按 `core/components/tool/editor-camera.cpp` 接入。

## 已停用组件

- `ModelComponent`、`GroundGrid` 的注册宏已注释，不能按残留文件名推断可用；模型渲染链路的现状见 [Renderer 踩坑记录](../../renderer/resources/pitfalls.md)。
