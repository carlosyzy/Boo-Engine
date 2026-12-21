# audio.h

[engine/core/audio/audio.h](../../../../engine/core/audio/audio.h)

```cpp
Audio();
virtual void setVolume(float volume);
float getDuration();
float getLifetime();
const EAudioState getState();
bool isReleased();
~Audio();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
bool initMiniaudio(ma_engine *engine);
bool initOHAudio();
void setAudioAsset(AudioAsset *audioAsset);
```

## 音频状态与平台

EAudioState 定义在 audio.h：None/Playing/Paused/Stopped。initMiniaudio 仅适用于桌面/Android 分支，initOHAudio 仅适用于 HarmonyOS；上方摘录合并显示条件编译声明，业务使用管理器创建实例。
