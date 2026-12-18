# Component 输出说明

- `node->addComponent("ExampleUI")` 返回 `Component*`，用 `dynamic_cast` 转成具体类型后即可访问成员。
- 挂载后组件随节点的激活状态参与每帧更新：初始化进入 `OnAwake`，启用时进入 `OnEnable`，每帧依次 `Update`、`LateUpdate`，停用时进入 `OnDisable`，销毁时进入 `OnDestroy`。
- 节点被销毁或调用 `component->destroy()` 后，组件在延迟清理阶段被回收，并触发 `OnDisable`、`OnDestroy`。
- `_layer = Layer2D` 的组件只在 2D 层工作，`Layer3D` 同理。
