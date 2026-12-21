---
name: component
description: 实现、注册和挂载 Boo 自定义组件。
---

# Component

自定义组件继承 `Boo::Component`，头文件包含 `core/component/component.h` 与 `core/component/component-register.h`，其余指针类型优先前向声明。

构造签名为 `(std::string name, Boo::Node* node, std::string uuid = "")`，默认参数只写在头文件声明中。六个纯虚生命周期方法均须实现：

| 方法 | 用途 |
|---|---|
| `OnAwake` | 初始化 |
| `OnEnable` / `OnDisable` | 重复启停的监听注册与注销，成对使用 |
| `Update` / `LateUpdate` | 每帧逻辑 |
| `OnDestroy` | 最终清理 |

在头文件末尾用 `REGISTER_COMPONENT(ClassName, "描述")` 注册，之后通过 `node->addComponent("ClassName")` 挂载。2D / 3D 专用组件在构造时把 `_layer` 设为 `EComponentLayer::Layer2D` / `Layer3D`。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：Component 的声明与源码位置。
- [踩坑记录](resources/pitfalls.md)：注册名、头文件可见性与清理约定。
- [组件头文件模板](templates/component.h)
- [组件源文件模板](templates/component.cpp)
