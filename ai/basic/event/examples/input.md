# Event 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"

uint64_t listenMessage(Boo::Component* owner) {
    return Boo::event->on("ExampleMessage",
        [](std::string message) { (void)message; }, owner);
}

void emitMessage() {
    Boo::event->emit("ExampleMessage", std::string("hello"));
}

// 所属对象销毁时：Boo::event->off(listenerId);
```

监听引擎启动事件：

```cpp
void onLaunch() { LOGI("onLaunch"); }
Boo::event->on(Boo::EventEngine_Launch, onLaunch);
```
