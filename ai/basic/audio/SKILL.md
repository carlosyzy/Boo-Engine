---
name: audio
description: 播放与清理背景音乐、音效并调整音量。
---

# Audio

通过 `Boo::audioManager` 播放音频，头文件 `core/audio/audio-manager.h`。

```cpp
AudioMusic* playMusic(std::string audioPath, bool loop);   // 背景音乐，返回实例
void playSound(std::string audioPath);                      // 音效，不返回实例
```

两者也接受 `AudioAsset*` 作为第一个参数。路径加载目前只启用 MP3。

背景音乐的控制接口在 `AudioMusic`（`core/audio/audio-music.h`）：`play`、`pause`、`resume`、`stop`、`setVolume`、`destroy`。管理器整体音量用 `AudioManager::setVolume` / `getVolume`。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：AudioManager、Audio、AudioMusic 的声明与源码位置。
- [audio.h](../../../engine/core/audio/audio.h)
- [audio-music.h](../../../engine/core/audio/audio-music.h)
- [踩坑记录](resources/pitfalls.md)：实例归属与清理约定。
