# Component 踩坑记录

## 注册

- `REGISTER_COMPONENT(ClassName, "描述")` 通过 `#ClassName` 注册，注册名来自第一个参数的类名，第二个参数只是描述。添加时使用 `addComponent("ClassName")`，不要传描述文字。
- 注册宏写在头文件末尾，每个自定义组件都要注册。

## 头文件可见性

- 继承 `Component` 与使用注册宏时，基类头文件和宏头文件必须在编译期可见，不能只做前向声明。
- 头文件中其余指针类型（如 `Boo::Node*`）优先前向声明；源文件再引入实现所需的完整头文件。通用规则见 [Boo 踩坑记录](../../boo/resources/pitfalls.md)。

## 构造函数

- 签名固定为 `ClassName(std::string name, Boo::Node* node, std::string uuid)`，并转调 `Boo::Component(name, node, uuid)`。
- 默认参数 `uuid = ""` 只放在头文件声明中，源文件定义不重复写默认值。

## 生命周期

- 六个纯虚方法都必须实现，即使方法体为空。
- 初始化用 `OnAwake`；重复启停的监听放在 `OnEnable` / `OnDisable` 成对处理；最终清理用 `OnDestroy`。
- 不要手动调用生命周期方法，也不要 `delete` 场景中的节点；使用 `destroy`。
- 组件内注册的事件、定时任务、输入监听要在 `OnDisable` / `OnDestroy` 中注销，见 [Event](../../event/SKILL.md)、[Game](../../game/SKILL.md)、[Input](../../input/SKILL.md)。
