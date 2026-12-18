# Game 输出说明

- `openScene(scene)` 后，该场景成为当前场景，旧场景被销毁；`scene->getRoot2D()` 返回 2D 根节点，可直接添加子节点。
- `schedule` 返回任务 ID，从 0 开始，每 `interval` 秒触发一次；`scheduleOnce` 在 `interval` 秒后触发一次。
- `unschedule(id)` 生效于下一次 scheduler update 开头。
- `post` 提交的任务在引擎主循环中执行。
