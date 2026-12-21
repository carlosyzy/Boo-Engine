# Event 输出说明

- `on` 返回监听 ID，从 0 开始；`emit` 同名、同参数类型的事件时，对应的所有监听被调用。
- `emit` 的参数类型必须与注册时的回调类型一致，否则不会命中监听。
- `off(id)` 之后该监听不再触发；`off(eventName)` 会取消该事件的全部监听。
- `Boo::EventEngine_Launch` 在引擎启动完成时发出，此时 `game`、`screen`、`assetManager` 等全局实例已可用。
