---
name: event
description: 监听和发出 Boo 无参、整数及字符串事件。
---

# Event

`Boo::event->on` 支持 void()、void(int)、void(std::string) 三类回调，第三参数可传组件 target；emit 必须使用相同参数类型。
返回值为 uint64_t 监听 ID，0 也是合法 ID。使用 `off(id)` 精确注销；`off(eventName)` 会取消该事件的全部监听。
组件内优先传 this 记录所属组件，仍按生命周期清理。内置事件包含 Launch、Window_restore、Window_minimize。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
