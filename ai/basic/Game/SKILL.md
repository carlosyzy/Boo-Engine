---
name: game
description: 配置引擎启动、切换场景与使用调度器。
---

# Game

启动配置分为 `WindowConfig` 和 `InitConfig`；平台与引擎初始化接口以engine.h及core/game.h为准。
创建 Scene 后立即 `Boo::game->openScene(scene)`，再取得根节点并添加组件。
定时任务通过 `Boo::schedulerManager` 管理；组件销毁前取消捕获 this 的任务。场景切换应在 Update 等受控位置完成，避免在资源回调里销毁当前场景。
设计分辨率由InitConfig的designWidth/designHeight指定；UIDesignFitMode支持None、Width、Height、Full。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
