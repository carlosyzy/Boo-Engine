# Audio API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## audio-manager.h

[engine/core/audio/audio-manager.h](../../../../engine/core/audio/audio-manager.h)

```cpp
AudioManager();
~AudioManager();
AudioMusic *playMusic(std::string audioPath, bool loop);
AudioMusic *playMusic(AudioAsset *audioAsset, bool loop);
void playSound(std::string audioPath);
void playSound(AudioAsset *audioAsset);
void setVolume(float volume);
float getVolume();
void destroy();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void update(float dt);
```
