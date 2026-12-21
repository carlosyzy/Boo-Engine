# Game 踩坑记录

## 启动配置

- `setting.json` 必须存在且是合法 JSON，AssetManager 构造时直接解析，当前没有异常兜底；设计尺寸应为正数。
- 缺省 `uiWidth` / `uiHeight` 为 100，`fps` 为 60；初始化时 `fps<=0` 回退 60，超过 120 钳制到 120，`AlphaTime<=0` 设为 0.01。`setFrameRate` 本身没有同样钳制，业务传正数。
- `WindowConfig` / `InitConfig` 虽保留声明，但当前 `Game::init` 只接收平台封装指针，不要虚构接收 `InitConfig` 的 `init` 重载。
- Linux 的 `Game::init` 当前只记录平台指针，Engine 也没有 Linux `init` 重载，不能宣称已完成 Linux 运行链路。

## 初始化顺序

Engine 构造时创建 `game`、`event`、`input`、`scheduler`；平台 `init` 之后才有 `screen`、`assetManager`、`audioManager`。业务场景在 `Boo::EventEngine_Launch` 回调中创建。

每帧顺序为 Scene Update → 音频/资源/调度 → Scene LateUpdate → 渲染 → 延迟清理。

## 场景切换

- `openScene` 前校验场景非空且不是当前场景：实现先取 name 后判空，并会销毁旧场景。
- 场景切换应在 Update 等受控位置完成，避免在资源回调里销毁当前场景；回调中不要切换场景后继续使用旧场景对象。

## 调度器

- 任务 ID 从 0 开始，`-1` 表示未注册；不要把 0 当作未注册。
- 组件销毁前取消捕获 `this` 的任务，避免悬空指针。
- 回调中避免继续新增任务，`unordered_map` 迭代器可能失效；可先记录请求，在后续组件 Update 中提交。
- 卡帧不会补齐错过的周期。
- `post` 只负责排入主循环，捕获对象的存活由调用方保证。
