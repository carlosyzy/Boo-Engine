# Boo Engine 使用避坑记录

本文档定义了在 Boo Engine 中创建示例项目的规范和工作流程，保留开发中容易出错的事项与对应示例。
本文只涉及引擎使用，不记录具体游戏的业务功能。

---

## 头文件引用规范（重点）

### 规范内容
- **所有引擎头文件引用都不包含 "engine/" 前缀**
- **头文件中优先使用前向声明，避免直接引入不必要的引擎头文件**
- **源文件中引入实现所需的完整引擎头文件**
- 引用路径从 engine 目录后开始

### 头文件规范

#### 优先使用前向声明
```cpp
// 正确：头文件中使用前向声明
namespace Boo {
    class Scene;
    class Node;
}

class MyScene {
private:
    Boo::Scene* m_scene;
};
```

#### 可直接引入的情况
使用引擎定义的枚举或结构体时，引入对应的类型头文件：
```cpp
#include "core/scene/node-type.h"

class MyComponent {
private:
    Boo::ENodeLayer m_layer;
};
```

继承引擎类与使用注册宏时，基类和宏必须在编译期可见，不能仅做前向声明：
```cpp
#include "core/component/component.h"
#include "core/component/component-register.h"
```

### 源文件规范

```cpp
#include "boo.h"
#include "log.h"
#include "core/scene/scene.h"
#include "core/scene/node-2d.h"
```

### 正确示例总结

| 文件类型 | 做法 |
|---------|------|
| `.h` 文件 | 指针类型优先前向声明；基类、宏、枚举和按值使用的完整类型按需 include |
| `.cpp` 文件 | 引入实现所需的完整头文件 |

### 错误示例
```cpp
// 错误：仅为声明一个Scene指针，在.h中引入全部引擎功能
#include "boo.h"
#include "core/scene/scene.h"

// 错误：继承Component却只前向声明Component，基类定义不可见
// namespace Boo { class Component; }
// class MyComponent : public Boo::Component { ... };
```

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

## 场景维度规范

### 2D 场景
- 使用 `Node2D` 节点作为父节点
- 创建 2D 相机：`Camera` 组件 + `setProjection(ECameraProjection::Ortho)`
- 相机添加 `ENodeGroup::Node2D` 可见组
- 使用 `UISprite`、`UIBMFontText` 等实际存在的 UI 组件
- 坐标以设计分辨率为基准

### 3D 场景
- 使用 `Node3D` 节点作为父节点
- 创建 3D 相机：`Camera` 组件 + `setProjection(ECameraProjection::Perspective)`
- 相机添加 `ENodeGroup::Node3D` 可见组
- 使用 `MeshRenderer` 等 3D 组件
- 坐标系：世界坐标

### 混合场景（2D + 3D）
- 创建两个相机：一个用于 3D 场景，一个用于 UI
- 3D 相机设置较低的 `priority`（如 0）
- 2D UI 相机设置较高的 `priority`（如 100）以覆盖在 3D 场景之上

---

## 自定义组件规范

### 场景核心组件

按原有示例组织方式，将 UI 与 3D 内容分别交给以下组件；按实际场景维度使用：

| 组件名称 | 挂载节点 | 职责 |
|---------|---------|------|
| `<scene_name>-ui` | root2D | 管理 2D UI 元素和 2D 相机 |
| `<scene_name>-root` | root3D | 管理 3D 对象和 3D 相机 |

### 组件文件结构

下列代码中的 `<...>` 是需要替换的模板名称。

#### 头文件 (.h)

```cpp
// <scene_name>-ui.h
#ifndef <SCENE_NAME>_UI_H
#define <SCENE_NAME>_UI_H

#include "core/component/component.h"
#include "core/component/component-register.h"

namespace Boo {
    class Node;
}

class <SceneName>UI : public Boo::Component {
public:
    <SceneName>UI(std::string name, Boo::Node* node, std::string uuid = "");
    ~<SceneName>UI() override;

    void OnAwake() override;
    void OnEnable() override {}
    void Update(float deltaTime) override {}
    void LateUpdate(float deltaTime) override {}
    void OnDisable() override {}
    void OnDestroy() override;

private:
    void createCamera2D();
};

REGISTER_COMPONENT(<SceneName>UI, "场景UI组件")

#endif // <SCENE_NAME>_UI_H
```

#### 源文件 (.cpp)

```cpp
// <scene_name>-ui.cpp
#include "<scene_name>-ui.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"
#include "core/renderer/camera.h"

<SceneName>UI::<SceneName>UI(std::string name, Boo::Node* node, std::string uuid)
    : Boo::Component(name, node, uuid) {
    _layer = Boo::EComponentLayer::Layer2D;
}

<SceneName>UI::~<SceneName>UI() {}

void <SceneName>UI::OnAwake() {
    LOGI("<SceneName>UI::OnAwake");
    createCamera2D();
}

void <SceneName>UI::OnDestroy() {
    LOGI("<SceneName>UI::OnDestroy");
}
```

#### 构造函数规范

自定义组件使用以下构造函数签名：

```cpp
ClassName::ClassName(std::string name, Boo::Node* node, std::string uuid)
    : Boo::Component(name, node, uuid) {}
```

默认参数 `uuid = ""` 放在头文件声明中，源文件定义不重复写默认值。

#### 组件注册

每个自定义组件在头文件末尾添加注册宏：

```cpp
REGISTER_COMPONENT(ClassName, "组件描述")
```

**容易出错**：注册名来自第一个参数的类名，第二个参数只是描述。因此添加时使用 `addComponent("ClassName")`，不是描述文字。

### 相机创建规范

#### 2D 相机创建
```cpp
void createCamera2D() {
    auto* node = getNode();
    auto* cameraNode = new Boo::Node2D("Camera2D");
    node->addChild(cameraNode);

    auto* camera = dynamic_cast<Boo::Camera*>(cameraNode->addComponent("Camera"));
    if (camera) {
        camera->addGroupID(Boo::ENodeGroup::Node2D);
        camera->setProjection(Boo::ECameraProjection::Ortho);
        camera->setPriority(100);
    }
}
```

#### 3D 相机创建
```cpp
void createCamera3D() {
    auto* node = getNode();
    auto* cameraNode = new Boo::Node3D("Camera3D");
    cameraNode->setPosition(0, 5, 10);
    cameraNode->setEulerAngles(-20, 0, 0);
    node->addChild(cameraNode);

    auto* camera = dynamic_cast<Boo::Camera*>(cameraNode->addComponent("Camera"));
    if (camera) {
        camera->addGroupID(Boo::ENodeGroup::Node3D);
        camera->setProjection(Boo::ECameraProjection::Perspective);
        camera->setPriority(0);
    }
}
```

当前相机通过 `setProjection`、`addGroupID` 和 `setPriority` 配置；不要沿用旧版 `setIsOnScreen`、`setDepth`、`setPerspective` 调用。

### 相机创建决策表

| 场景维度 | `<scene_name>-ui` | `<scene_name>-root` |
|---------|------------------|-------------------|
| 2D | 创建 2D 相机 | 不创建相机 |
| 3D | 不创建相机 | 创建 3D 相机 |
| 混合 | 创建 2D 相机 | 创建 3D 相机 |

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
```cpp
#ifndef <SCENE_NAME>_SCENE_H
#define <SCENE_NAME>_SCENE_H

namespace Boo {
    class Scene;
}

class <SceneName>Scene {
public:
    <SceneName>Scene();
    ~<SceneName>Scene();

    void create();
    void destroy();

private:
    Boo::Scene* m_scene;
};

#endif // <SCENE_NAME>_SCENE_H
```

---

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

## 资源管理

### 资源路径约定
- 纹理示例：`assets/<project_name>/textures/`
- 模型示例：`assets/<project_name>/models/`
- 音频示例：`assets/<project_name>/audios/`

### 资源加载
```cpp
// 传入相对assets根目录的路径，不包含assets/前缀。
auto* texture = dynamic_cast<Boo::TextureAsset*>(
    Boo::assetManager->loadAsset("<project_name>/textures/image.png")
);

auto* model = dynamic_cast<Boo::GLBAsset*>(
    Boo::assetManager->loadAsset("<project_name>/models/model.glb")
);
```

源文件按所用完整类型引入 `core/asset/texture-asset.h`、`core/asset/glb-asset.h`。GLB文件加载得到GLBAsset，不是MeshAsset。

---

## 本地缓存接口规范

读取统一使用 `Boo::LocalUtil::getInt/getString/getBool/getFloat`，写入使用对应 `set` 接口，头文件为 `core/util/local-util.h`。
键缺失时读取接口会保存并返回默认值；已有错误类型需要调用方按契约处理。
`TimeUtil::nowTime()` 返回 `long long` 类型的纪元毫秒；按字符串持久化后，参与计算前严格转换，不要截断成32位整数。

---

## 文档维护约定

本文件用于保留容易出错的问题、正确示例与项目组织模板。后续按条目补充和修正，不用简短概述替换既有避坑说明。
引擎接口的完整声明与专项说明见[技能导航](structure.md)。本目录不记录具体游戏内的内容。
