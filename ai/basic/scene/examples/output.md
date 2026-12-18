# Scene 输出说明

- `new Boo::Scene("Example")` 后调用 `openScene`，场景成为当前场景；`getRoot2D()` 返回 2D 根节点。
- 节点 `Content` 挂到根节点下，尺寸为 720×1280，位置为 (0, 0, 0)，即设计分辨率下的屏幕中心。
- `getPosition` 返回 `Vec3`，示例中节点沿 y 轴上移 10。
- `setActive(false)` 后，该节点及其子树不再更新和渲染；重新 `setActive(true)` 可恢复。
- `node->destroy()` 由引擎在延迟清理阶段回收节点及其子节点和组件。
