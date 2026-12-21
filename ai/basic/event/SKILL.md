---
name: event
description: 监听和发出 Boo 无参、整数及字符串事件。
---

# Event

通过 `Boo::event` 注册监听和发出事件，头文件 `core/event/event.h`。

## 监听

```cpp
uint64_t on(const std::string& eventName, std::function<void()> call, Component* target = nullptr);
uint64_t on(const std::string& eventName, std::function<void(int)> call, Component* target = nullptr);
uint64_t on(const std::string& eventName, std::function<void(std::string)> call, Component* target = nullptr);
```

返回 `uint64_t` 监听 ID。第三个参数可传入所属组件，用于按生命周期清理。

## 发出与注销

```cpp
void emit(const std::string& eventName);
void emit(const std::string& eventName, int value);
void emit(const std::string& eventName, std::string value);
void off(uint64_t id);                    // 精确注销
void off(const std::string& eventName);   // 取消该事件的全部监听
```

## 内置事件

| 常量 | 事件名 | 时机 |
|---|---|---|
| `EventEngine_Launch` | `Launch` | 引擎启动完成，业务在此创建场景 |
| `EventEngine_Window_Restore` | `Window_restore` | 窗口还原 |
| `EventEngine_Window_Minimize` | `Window_minimize` | 窗口最小化 |

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：Event 的声明与源码位置。
- [踩坑记录](resources/pitfalls.md)：监听 ID 与回调类型匹配。
