# Event使用示例

```cpp
#include "boo.h"

uint64_t listenMessage(Boo::Component* owner) {
    return Boo::event->on("ExampleMessage",
        [](std::string message) { (void)message; }, owner);
}
void emitMessage() {
    Boo::event->emit("ExampleMessage", std::string("hello"));
}
// 所属对象销毁时Boo::event->off(listenerId)。
```
