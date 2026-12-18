---
name: game
description: 配置引擎启动、切换场景、使用调度器与主循环投递任务。
---

# Game

`Boo::game` 是引擎入口。Engine 构造接收 `projectName`，`Game::init` 接收平台封装指针；运行配置从项目根 `setting.json` 读取，见 [启动配置](resources/startup.md)。

场景切换：创建 Scene 后立即 `Boo::game->openScene(scene)`，再取得根节点并添加内容。

定时任务通过 `Boo::schedulerManager` 管理，单位为秒：`schedule(callback, interval)` 周期执行，`scheduleOnce(callback, interval)` 执行一次，`unschedule(id)` 取消。

跨线程访问节点前，用 `Boo::game->post(job)` 把任务排入引擎循环。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：Game 与 SchedulerManager 的声明与源码位置。
- [scheduler-manager.h](../../../engine/core/scheduler/scheduler-manager.h)
- [启动配置](resources/startup.md)：`setting.json` 字段与默认值。
- [踩坑记录](resources/pitfalls.md)：场景切换、调度与主循环的易错点。
- [setting.json 模板](templates/setting.json)
