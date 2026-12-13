---
name: boo
description: 访问 Boo 全局模块、屏幕适配与引擎启动入口。
---

# Boo

使用 `#include "boo.h"`，具体类型另引入对应头文件。全局实例为 `game/event/screen/assetManager/input/audioManager/schedulerManager/profiler`。
`screen` 的类型为 `Screen*`，资源管理器类型为 `AssetManager*`。2D/3D 节点均继承 Node。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
