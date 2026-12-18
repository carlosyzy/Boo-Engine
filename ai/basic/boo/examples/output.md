# Boo 输出说明

- `getDesignWidth` / `getDesignHeight` 返回项目 `setting.json` 中 `Project.uiWidth` / `Project.uiHeight` 的值；未配置时均为 100。
- `setDesignFitMode(UIDesignFitMode::Width)` 表示按宽度适配；可选值为 `None=0`、`Width=1`、`Height=2`、`Full=3`，与 `setting.json` 的 `Project.uiFitMode` 对应。
- 逻辑尺寸与物理尺寸可通过 `getLogicalWidth/Height`、`getPhysicalWidth/Height` 读取，窗口变化时由引擎更新。
