# Audio API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## audio-manager.h

[common/engine/core/audio/audio-manager.h](../../../../engine/core/audio/audio-manager.h)

```cpp
AudioManager();
~AudioManager();
void init();
Audio *playMusic(std::string audioPath, bool loop);
Audio *playMusic(AudioAsset *audioAsset, bool loop);
void playSound(std::string audioPath);
void playSound(AudioAsset *audioAsset);
void setVolume(float volume);
float getVolume();
void update(float dt);
void destroy();
```

## audio.h

[common/engine/core/audio/audio.h](../../../../engine/core/audio/audio.h)

```cpp
Audio(ma_engine *engine);
void init(AudioAsset *audioAsset, EAudioType type, float volume);
void play(bool loop = false);
void pause();
void resume();
void stop();
void setVolume(float volume);
float getVolume();
const EAudioState getState();
const EAudioType getType();
const float getStartTime();
const bool isValid();
void update(float dt);
void destroy();
~Audio();
```

## audio-type.h

[common/engine/core/audio/audio-type.h](../../../../engine/core/audio/audio-type.h)

注册宏与枚举定义见源码及模块Skill。
