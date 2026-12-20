---
name: scene
description: 组织 Boo Scene、Node2D、Node3D 及节点生命周期。
---

# Scene

> **禁止继承（硬性规则）**：`Scene` 与 `Node`（含 `Node2D` / `Node3D`）是引擎内部类型，不可以被继承。需要时直接 `new Scene` / `new Node2D` 实例化，自定义行为写成 `Component` 子类并通过 `addComponent` 挂到节点上。

Scene 提供 `getRoot2D` / `getRoot3D`。先 `openScene`，再从根节点添加内容。节点默认中心锚点，2D 设计原点在屏幕中心，x 向右、y 向上。

- 节点尺寸：`Node2D::setSize`。
- 激活状态：`setActive` 控制节点及其子树，`getActive` 读取自身状态，`getActiveInHierarchy` 读取含祖先的状态。
- 变换：`setPosition` / `setEulerAngles`（单位为度）/ `setRotation`（四元数）；位置通过 `getPosition` 返回的 `Vec3` 的 `getX/getY/getZ` 读取。
- 清理：场景拥有已挂载节点，节点拥有子节点和组件，使用 `destroy` 交由引擎清理。

组件启用与生命周期见 [Component](../component/SKILL.md)。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [API](resources/api.md)：Scene、Node、Node2D、Node3D 的声明与源码位置。
- [node.h](../../../engine/core/scene/node.h)
- [node-2d.h](../../../engine/core/scene/node-2d.h)
- [node-3d.h](../../../engine/core/scene/node-3d.h)
- [node-type.h](../../../engine/core/scene/node-type.h)
- [踩坑记录](resources/pitfalls.md)：继承禁令、尺寸与坐标系的易错点。
- [场景头文件模板](templates/scene.h)

3D 内容挂在 getRoot3D() 下，配置 Perspective Camera 并加入 ENodeGroup::Node3D；UI 仍可用独立正交相机叠加。