---
name: audio
description: 播放与清理背景音乐、音效并调整音量。
---

# Audio

`Boo::audioManager->playMusic(path, loop)` 返回 Audio*，playSound(path) 不返回实例。两者也支持 AudioAsset*。
Audio 支持 play/pause/resume/stop、音量和状态查询；音乐实例不随播完自动销毁，所属组件需在销毁时 stop/destroy 并清空引用。
AudioManager::setVolume/getVolume 控制管理器音量。

## 参考

- [API](resources/api.md)
- [示例](resources/example.md)
