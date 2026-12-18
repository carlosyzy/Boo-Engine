# Scene 踩坑记录

## 禁止继承 Scene 与 Node

`Scene`、`Node`、`Node2D`、`Node3D` 是引擎类型，节点由引擎管理生命周期，业务代码禁止继承出子类。直接实例化，自定义行为通过挂载 Component 实现。

```cpp
// 禁止：继承 Scene / Node / Node2D / Node3D
class MyScene : public Boo::Scene {};   // ✗ 不可继承
class MyNode : public Boo::Node2D {};    // ✗ 不可继承
class MyNode3 : public Boo::Node3D {};   // ✗ 不可继承
```

## 尺寸与坐标

- 静态 UI 显式 `setSize`，不要用 `setScale` 替代尺寸。
- 节点默认中心锚点，2D 设计原点在屏幕中心，x 向右、y 向上。
- `Vec3` 通过 `getX` / `getY` / `getZ` 读取，不直接访问 `x` / `y` / `z`。
- `setEulerAngles` 单位为度，`setRotation` 参数为四元数。

## 激活状态

- `setActive` 控制节点及其子树；`setEnabled` 只控制单个组件。
- `getActive` 是自身状态，判断祖先状态时使用 `getActiveInHierarchy`。

## 清理

- 不要手动 `delete` 场景中的节点，也不要手动调用组件生命周期方法；使用 `destroy` 交由引擎清理。
- 场景拥有已挂载节点，节点拥有子节点和组件，`destroy` 会一并清理。
