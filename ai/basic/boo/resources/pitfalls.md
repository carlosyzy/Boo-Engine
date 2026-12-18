# Boo 踩坑记录

## 头文件引用规范

- 所有引擎头文件引用都不包含 `engine/` 前缀，引用路径从 engine 目录内开始，如 `core/scene/node-2d.h`。
- 头文件（`.h`）中指针类型优先使用前向声明，避免直接引入不必要的引擎头文件。
- 源文件（`.cpp`）中引入实现所需的完整引擎头文件。

### 优先使用前向声明

```cpp
// 正确：头文件中只前向声明
namespace Boo {
    class Scene;
    class Node;
}

class MyScene {
private:
    Boo::Scene* m_scene;
};
```

### 可直接引入的情况

使用引擎定义的枚举或结构体时，引入对应类型头文件：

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

| 文件类型 | 做法 |
|---------|------|
| `.h` 文件 | 指针类型优先前向声明；基类、宏、枚举和按值使用的完整类型按需 include |
| `.cpp` 文件 | 引入实现所需的完整头文件 |

### 错误示例

```cpp
// 错误：仅为声明一个 Scene 指针，在 .h 中引入全部引擎功能
#include "boo.h"
#include "core/scene/scene.h"

// 错误：继承 Component 却只前向声明 Component，基类定义不可见
// namespace Boo { class Component; }
// class MyComponent : public Boo::Component { ... };
```

## 全局模块限制

- `profiler` 仅保留全局指针与前向声明，当前 Profiler 类实现整体注释，不能调用旧调试面板 API。
- 全局实例由引擎在启动阶段创建：平台 `init` 之后才有 `screen`、`assetManager`、`audioManager`；在 `Launch` 事件回调中使用它们，细节见 [Game 踩坑记录](../../game/resources/pitfalls.md)。
