# Boo Engine技能导航

本目录维护引擎基础能力（basic）与通用资源制作工具（tool），不维护特定游戏的业务规则。使用引擎 API 前先读[引擎使用避坑记录](engine-usage-pitfalls.md)，再按功能选择 Skill。
基础能力的 SKILL.md 记录使用契约，resources/api.md 提供声明与 engine 源码链接，example.md 给出调用片段；forms.md 说明 C++ 参数约定。
示例中的资源路径仅演示API，运行时由调用方提供实际资源。

## 通用工具

工具入口记录输入输出与制作流程，resources 提供详细原理、格式和验收规则。源目录、输出位置、字体、字符集和资源分组由调用项目提供；工具文档不依赖某个游戏的资源或专用脚本。

| Skill | 用途 |
|-------|------|
| [Atlas](tool/atlas/SKILL.md) | 散图打包、图集格式转换、裁剪兼容与验收 |
| [BMFont](tool/bm-font/SKILL.md) | 字符集维护、位图字体制作、排版度量与缺字检查 |

## 引擎基础能力

| Skill | 用途 |
|-------|------|
| [Boo](basic/boo/SKILL.md) | 全局模块与Screen |
| [Game](basic/game/SKILL.md) | 引擎配置、场景切换、SchedulerManager |
| [Scene](basic/scene/SKILL.md) | 节点、坐标、激活与销毁 |
| [Component](basic/component/SKILL.md) | 注册宏、层级、生命周期 |
| [Renderer](basic/renderer/SKILL.md) | 相机、精灵、图集、字体、遮罩、粒子 |
| [Asset](basic/asset/SKILL.md) | 分帧加载、JSON/GLB/图集 |
| [Input](basic/input/SKILL.md) | 触摸、滚轮与输入拦截 |
| [Event](basic/event/SKILL.md) | 无参/整数/字符串事件 |
| [Audio](basic/audio/SKILL.md) | 音乐、音效、音量与清理 |
| [LocalStorage](basic/local-storage/SKILL.md) | LocalUtil缓存与TimeUtil时间接口 |
| [UIComponents](basic/ui-components/SKILL.md) | 引擎按钮、滑动条、输入拦截 |
