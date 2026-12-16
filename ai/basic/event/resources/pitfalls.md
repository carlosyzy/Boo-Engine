# Event 踩坑记录

- 回调类型与 `emit` 参数必须匹配：只支持 `void()`、`void(int)`、`void(std::string)` 三类，其他参数类型不能注册。
- 监听 ID 从 0 开始，0 也是合法 ID，不能把 0 当作“未注册”。
- `off(id)` 精确注销单个监听；`off(eventName)` 会取消该事件的全部监听，慎用。
- 组件内注册时传 `this` 作为 `target`，但仍需按生命周期在 `OnDisable` / `OnDestroy` 中调用 `off` 清理，不要依赖引擎自动注销。
