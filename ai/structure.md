# Boo Engine 技能导航

本目录维护引擎基础能力（basic）与通用资源制作工具（tool），不维护特定游戏的业务规则。跨模块的项目约定见 [项目约定](pitfalls.md)，各模块的易错点见各自 skill 的 `resources/pitfalls.md`。

## Skill 目录结构

每个 skill 固定采用以下结构，没有内容的目录不创建：

```text
<skill-name>/
├── SKILL.md          # 必须：frontmatter（name、description）+ 用法 + 示例与参考链接
├── examples/         # 输入 / 输出示例
│   ├── input.md      # 调用代码或工具输入
│   └── output.md     # 运行结果或工具产物
├── templates/        # 可复用的模板（.h、.cpp、.json）
└── resources/        # 参考资料
    ├── api.md        # basic：声明与 engine 源码链接
    ├── <class>.md     # 每个类/资源类型一个文件，声明与源码链接
    ├── pitfalls.md   # 本 skill 的踩坑记录
    └── <专题>.md     # startup、trail、list-view、workflow、format 等
```

示例中的资源路径仅用于演示 API，运行时由调用方提供实际资源。

## 通用工具

| Skill | 用途 |
|-------|------|
| [atlas](tool/atlas/SKILL.md) | 散图打包、图集格式转换、裁剪兼容与验收 |
| [bm-font](tool/bm-font/SKILL.md) | 字符集维护、位图字体制作、排版度量与缺字检查 |
| [glsl-to-spv](tool/glsl-to-spv/SKILL.md) | 离线编译 Vulkan SPIR-V，随附编译器位于 `resources/bin/` |

## 引擎基础能力

| Skill | 用途 |
|-------|------|
| [boo](basic/boo/SKILL.md) | 全局模块、Screen 屏幕适配、头文件引用规范 |
| [game](basic/game/SKILL.md) | 启动配置、场景切换、SchedulerManager、主循环投递 |
| [animation](basic/animation/SKILL.md) | 节点 TRS、GLB 骨骼动画、循环、时间与绑定 |
| [scene](basic/scene/SKILL.md) | 节点、坐标、激活与销毁 |
| [component](basic/component/SKILL.md) | 自定义组件、注册宏、层级、生命周期 |
| [renderer](basic/renderer/SKILL.md) | 相机、MeshRenderer 网格渲染、精灵、图集、字体、遮罩、粒子、拖尾 |
| [components](basic/components/SKILL.md) | `core/components` 下的内置组件：按钮、滑动条、输入拦截、虚拟列表、EditorCamera、[GLBModel 模型显示](basic/components/resources/glb-model.md) |
| [asset](basic/asset/SKILL.md) | 分帧加载、JSON/SPIR-V/图集、GLB 模型资源 |
| [input](basic/input/SKILL.md) | 触摸、滚轮与输入拦截 |
| [event](basic/event/SKILL.md) | 无参/整数/字符串事件 |
| [audio](basic/audio/SKILL.md) | 音乐、音效、音量与清理 |
| [util](basic/util/SKILL.md) | `core/util` 下的工具：LocalUtil、TimeUtil、JsonUtil、FileUtil、FmtUtil、UuidUtil、SdfUtil |
| [graphics](basic/graphics/SKILL.md) | JSON 材质、纹理槽与属性；GLSL 着色器约定、内置 2D 着色器、push constant、离线编译 |

底层源码定位：core/gfx 为 Vulkan 设备、资源、帧缓冲与渲染通道；core/math 为向量/矩阵/四元数；core/font 为字体解析和排版；core/platforms 为平台资源、窗口与 Surface。它们通过既有 Renderer/Asset/Scene skill 定位源码，不为每个内部类新建 skill。已停用的实现（Profiler、SkyComponent、ModelComponent、GroundGrid、SceneAsset）不能按残留文件名推断可用，详见各 skill 的踩坑记录。

## 命名与目录约定

- 目录名统一小写，多词用连字符：`ui-components` 已并入 `components`，`local-storage` 已并入 `util`，`glsl-to-spv`。
- skill 目录名与 frontmatter 的 `name` 一致，入口固定为 `SKILL.md`。
- 示例代码放在 `examples/`，可复用模板放在 `templates/`，参考与踩坑放在 `resources/`，文件名小写。
- 新增或重命名时同步更新 `structure.md` 与相关引用；Markdown 使用相对链接，大小写必须与磁盘一致。
- 随附第三方二进制保留原始文件名，放在 `resources/bin/`；代码中的类名和 API 标识符保留源码大小写。
- 脚本、输出素材按需使用 `scripts/`、`assets/`，不创建空目录。
- API 文件只列业务可调用的公开接口；`_` 前缀、受保护或仅由引擎调用的接口统一放在文件末尾的“引擎内部接口”代码块，业务不要调用。
