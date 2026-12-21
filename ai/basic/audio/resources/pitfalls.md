# Audio 踩坑记录

- 播放控制位于 `AudioMusic`，不在 `Audio` 基类；成员保存 `AudioMusic*`，并引入 `core/audio/audio-music.h`。
- 组件退出时对保存的音乐执行 `stop` / `destroy` 并清空引用。
- 实例由管理器池持有，业务不能 `delete`。
- `playMusic` 可能返回 `nullptr`，应先检查再使用。
- 路径加载目前只启用 MP3，不要假设其他音频格式可用。
