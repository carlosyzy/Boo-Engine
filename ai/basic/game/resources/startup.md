# 启动配置

依据 `engine.cpp`、`core/game.cpp::_initSetting` 和 `core/asset/asset-manager.cpp::_loadSetting`。

桌面项目布局为 `<assetsRoot>/<projectName>/setting.json` 与 `<assetsRoot>/<projectName>/assets/`。移动端以 FileLoader 的平台资源接口为准。Game 在桌面平台把 FileLoader 根设置为 `assetsRoot/projectName`。

## 字段

| 字段 | 含义 | 默认值 |
|---|---|---|
| `BooEngine` | 配置格式版本标记 | — |
| `Project.uiWidth` / `Project.uiHeight` | 设计分辨率，对应 `Screen::getDesignWidth/Height` | 100 |
| `Project.uiFitMode` | 适配模式，对应 `UIDesignFitMode`：None=0、Width=1、Height=2、Full=3 | — |
| `Project.fps` | 目标帧率 | 60 |
| `AlphaTime` | 窗口透明度过渡时间 | — |

完整样例见 [setting.json 模板](../templates/setting.json)。默认值、钳制规则和解析限制见 [踩坑记录](pitfalls.md)。

## 启动顺序

1. Engine 构造：创建 `Game`、`event`、`input`、`schedulerManager`。
2. 平台 `init`：创建 `screen`、`assetManager`、`audioManager`，并读取 `setting.json`。
3. 发出 `Boo::EventEngine_Launch`：业务在此回调中创建并打开场景，见 [Event](../../event/SKILL.md)。

每帧顺序为 Scene Update → 音频/资源/调度 → Scene LateUpdate → 渲染 → 延迟清理。
