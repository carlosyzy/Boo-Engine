---
name: boo
description: 引入 boo.h 访问 Boo 全局模块，并使用 Screen 做屏幕适配。
---

# Boo

`#include "boo.h"` 后可访问全局实例：`game`、`event`、`screen`、`assetManager`、`input`、`audioManager`、`schedulerManager`、`profiler`，均在 `Boo` 命名空间。具体类型另引入对应头文件；`screen` 的类型为 `Screen*`，资源管理器类型为 `AssetManager*`。

屏幕适配通过 `Boo::screen->setDesignFitMode` 切换，`getDesignWidth` / `getDesignHeight` 读取设计尺寸。设计分辨率来自项目 `setting.json`，见 [Game 启动配置](../game/resources/startup.md)。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：全局声明、Screen 接口与公共枚举。
- [screen.h](../../../engine/core/screen/screen.h)
- [踩坑记录](resources/pitfalls.md)：头文件引用规范与全局模块限制。
