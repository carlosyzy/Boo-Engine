---
name: scene
description: 组织 Boo Scene、Node2D、Node3D 及节点生命周期。
---

# Scene

> **禁止继承（硬性规则）**：`Scene` 与 `Node`（含 `Node2D`/`Node3D`）是引擎内部类型，**不可以被继承**。
> 业务代码禁止写出 `class MyScene : public Boo::Scene` 或 `class MyNode : public Boo::Node2D` 这类定义。
> 需要场景/节点时直接 `new Scene` / `new Node2D` 实例化；自定义行为一律写成 `Component` 子类，通过 `addComponent` 挂到节点上。

Scene 提供 getRoot2D/getRoot3D。先 openScene，再从根节点添加内容；节点/场景只直接实例化、不继承，业务行为交给组件。
Node2D 与 Node3D 均继承 Node。节点默认中心锚点，2D 设计原点在屏幕中心，x 向右、y 向上。静态 UI 显式 setSize，不用 setScale 替代尺寸。
使用 setActive 控制节点及其子树激活，setEnabled 控制单个组件。getActive 是自身状态；需要判断祖先状态时使用 getActiveInHierarchy。
Vec3 通过 getX/getY/getZ 读取，不直接访问 x/y/z。setEulerAngles 单位为度，setRotation 参数为四元数。
场景拥有已挂载节点，节点拥有子节点和组件，使用 destroy 交由引擎清理。

## 参考

- [API](resources/api.md)：声明与源码位置。
- [示例](resources/example.md)：实际调用方式。
