# 启动配置

依据 `engine.cpp`、`core/game.cpp::_initSetting` 和 `core/asset/asset-manager.cpp::_loadSetting`。

桌面项目布局为 `<assetsRoot>/<projectName>/setting.json` 与 `<assetsRoot>/<projectName>/assets/`。移动端以 FileLoader 的平台资源接口为准。Game 在桌面平台把 FileLoader 根设置为 `assetsRoot/projectName`。

## 字段

| 字段 | 含义 | 默认值 |
|---|---|---|
| `BooEngine` | 引擎版本标记；当前不据此校验或切换引擎 | v1.0.0 |
| `Project.name` | 构建脚本使用的资源目录名，须与平台入口 Engine(projectName) 一致 | 构建脚本无默认值 |
| `Project.uiWidth` / `Project.uiHeight` | 设计分辨率，对应 `Screen::getDesignWidth/Height` | 100 |
| `Project.uiFitMode` | 适配模式：None=0 不缩放、Width=1 等比适配宽、Height=2 等比适配高、Full=3 分别缩放 X/Y（可能拉伸） | 0 |
| `Project.fps` | 目标帧率，1～120；<=0 回退 60，>120 限制为 120 | 60 |
| `AlphaTime` | 启动场景显示时间（秒）；<=0 时使用 0.01 秒 | 0.3 |

完整样例见 [setting.json 模板](../templates/setting.json)。默认值、钳制规则和解析限制见 [踩坑记录](pitfalls.md)。

## 启动顺序

1. Engine 构造：创建 `Game`、`event`、`input`、`schedulerManager`。
2. 平台 `init`：创建 `screen`、`assetManager`、`audioManager`，并读取 `setting.json`。
3. 发出 `Boo::EventEngine_Launch`：业务在此回调中创建并打开场景，见 [Event](../../event/SKILL.md)。

每帧顺序为 Scene Update → 音频/资源/调度 → Scene LateUpdate → 渲染 → 延迟清理。
