# Event API

源码：[event.h](../../../../engine/core/event/event.h)。所有方法通过Boo::event访问。

```cpp
uint64_t on(const std::string& eventName, std::function<void()> call, Component* target = nullptr);
uint64_t on(const std::string& eventName, std::function<void(int)> call, Component* target = nullptr);
uint64_t on(const std::string& eventName, std::function<void(std::string)> call, Component* target = nullptr);
void off(uint64_t id);
void off(const std::string& eventName);
void emit(const std::string& eventName);
void emit(const std::string& eventName, int value);
void emit(const std::string& eventName, std::string value);
```

EventEngine_Launch = "Launch"，EventEngine_Window_Restore = "Window_restore"，EventEngine_Window_Minimize = "Window_minimize"。
回调类型与emit参数须匹配；监听ID从0开始，0不能用作“未注册”的判断依据。
