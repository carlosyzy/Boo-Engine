# Boo Engine 使用避坑记录

本文档只保留跨模块的项目约定。各模块的易错点已经拆到对应 skill 的 `resources/pitfalls.md`。

| Skill | 使用避坑记录 |
|---|---|
| [boo](basic/boo/SKILL.md) | [使用避坑记录](basic/boo/resources/pitfalls.md) |
| [game](basic/game/SKILL.md) | [使用避坑记录](basic/game/resources/pitfalls.md) |
| [scene](basic/scene/SKILL.md) | [使用避坑记录](basic/scene/resources/pitfalls.md) |
| [component](basic/component/SKILL.md) | [使用避坑记录](basic/component/resources/pitfalls.md) |
| [renderer](basic/renderer/SKILL.md) | [使用避坑记录](basic/renderer/resources/pitfalls.md) |
| [asset](basic/asset/SKILL.md) | [使用避坑记录](basic/asset/resources/pitfalls.md) |
| [util](basic/util/SKILL.md) | [使用避坑记录](basic/util/resources/pitfalls.md) |
| [input](basic/input/SKILL.md) | [使用避坑记录](basic/input/resources/pitfalls.md) |
| [event](basic/event/SKILL.md) | [使用避坑记录](basic/event/resources/pitfalls.md) |
| [audio](basic/audio/SKILL.md) | [使用避坑记录](basic/audio/resources/pitfalls.md) |
| [graphics](basic/graphics/SKILL.md) | [使用避坑记录](basic/graphics/resources/pitfalls.md) |
| [components](basic/components/SKILL.md) | [使用避坑记录](basic/components/resources/pitfalls.md) |

---

## 项目目录结构

当创建一个新的示例项目时，可以在 `assets/` 和 `src/` 下创建对应的目录结构：

```text
assets/
└── <project_name>/
    ├── textures/
    ├── models/
    ├── audios/
    ├── fonts/
    └── materials/

src/
└── <project_name>/
    ├── <project_name>.h
    ├── <project_name>.cpp
    └── <scene_name>/
        ├── <scene_name>-scene.h
        ├── <scene_name>-scene.cpp
        └── components/
            ├── <scene_name>-ui.h/cpp
            └── <scene_name>-root.h/cpp
```

这是示例项目的组织约定，不是引擎强制的资源目录结构。资源加载路径始终相对 assets 根目录。

---

## 场景类型

### 场景命名规范

| 场景类型 | 目录名 | 说明 |
|---------|--------|------|
| 主页 | `home/` | 启动后的主界面 |
| 游戏 | `game/` | 核心交互场景 |
| 设置 | `settings/` | 设置界面 |
| 结算 | `result/` | 结果展示 |
| 加载 | `loading/` | 加载界面 |

以上是通用命名示例，不代表某个具体项目的现有场景。

---

## 项目创建工作流程

### 步骤 1：创建项目目录
- 在 `assets/` 下创建 `<project_name>/` 目录
- 在 `src/` 下创建 `<project_name>/` 目录
- 创建入口文件：`<project_name>.h` 和 `<project_name>.cpp`

### 步骤 2：创建场景
- 根据场景类型创建对应目录
- 创建 `<scene_name>-scene.h` 和 `<scene_name>-scene.cpp`
- 目录位置与前面的项目结构保持一致，不额外混用另一套 `scenes/` 层级

### 步骤 3：配置相机
- 根据维度（2D/3D/混合）创建对应相机
- 设置投影、可见性组与渲染优先级

### 步骤 4：集成到启动流程
- 在启动回调中引入并初始化项目入口
- 引擎启动事件为 `Boo::EventEngine_Launch`

---

## 文件命名规范

### 项目文件
- 项目入口：`<project_name>.h` / `<project_name>.cpp`

### 场景文件
- 场景头文件：`<scene_name>-scene.h`
- 场景源文件：`<scene_name>-scene.cpp`

### UI 组件
- `<component_name>.h` / `<component_name>.cpp`

---

## 代码规范

### 命名约定
- 类名：`PascalCase`（如：`ExampleScene`）
- 方法名：`camelCase`（如：`initScene`、`createUI`）
- 变量名：`camelCase`（如：`cameraNode`、`root2D`）
- 常量名：`UPPER_CASE`（如：`SCREEN_WIDTH`、`BOARD_SIZE`）

### 文件模板

#### 项目入口头文件 (`<project_name>.h`)
```cpp
#ifndef <PROJECT_NAME>_H
#define <PROJECT_NAME>_H

class <ProjectName> {
public:
    <ProjectName>();
    ~<ProjectName>();

    void init();
    void destroy();
};

#endif // <PROJECT_NAME>_H
```

#### 场景头文件 (`<scene_name>-scene.h`)
- 模板见 [scene.h](../engine/core/scene/scene.h)。

## 示例项目集成

### 在启动回调中集成
```cpp
#include "boo.h"
#include "log.h"
#include "<project_name>/<project_name>.h"

void onLaunch() {
    LOGI("onLaunch");
    // 示例入口必须在需要期间保持有效，具体生命周期由调用方管理。
    static <ProjectName> project;
    project.init();
}
```

在引擎启动前通过 `Boo::event->on(Boo::EventEngine_Launch, onLaunch)` 注册回调。

---
