# Audio 输出说明

- `playMusic` 返回 `AudioMusic*`，循环播放；`playSound` 播放一次音效，不返回实例。
- `music->setVolume(0.5f)` 只影响该音乐；`audioManager->setVolume` 影响管理器整体音量。
- `pause` / `resume` 暂停与恢复当前音乐；`stop` 停止播放。
- `destroy` 释放该音乐实例，之后指针不再可用。
