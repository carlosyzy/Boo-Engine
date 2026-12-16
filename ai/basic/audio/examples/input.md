# Audio 输入示例

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/audio/audio-music.h"

auto* music = Boo::audioManager->playMusic("audio/example-music.mp3", true);
// 示例路径由调用方替换为实际资源。
if (music) {
    music->setVolume(0.5f);
    music->pause();
    music->resume();
    // 所属组件销毁时：
    music->stop();
    music->destroy();
    music = nullptr;
}
Boo::audioManager->playSound("audio/example-sound.mp3");
Boo::audioManager->setVolume(0.8f);
```
