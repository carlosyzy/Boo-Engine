---
name: component
description: 实现、注册和清理 Boo 自定义组件。
---

# Component

头文件需包含基类 `core/component/component.h` 和注册宏 `core/component/component-register.h`，其余指针类型优先前向声明。
构造签名为 `(std::string name, Boo::Node* node, std::string uuid = "")`。六个纯虚生命周期方法均须实现。
`REGISTER_COMPONENT(ClassName, "描述")` 通过 `#ClassName` 注册；`addComponent("ClassName")` 使用类名，第二参数仅为描述。
2D/3D 专用组件在构造时设置 `_layer` 为 `EComponentLayer::Layer2D/Layer3D`。
初始化用 OnAwake，重复启停的监听用 OnEnable/OnDisable 配对，最终清理用 OnDestroy。不要手动调用生命周期方法或 delete 场景中的节点；使用 destroy。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
