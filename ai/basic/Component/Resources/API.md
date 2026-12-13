# Component API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## component.h

[common/engine/core/component/component.h](../../../../engine/core/component/component.h)

```cpp
const std::string getUuid();
const std::string getName();
Node *getNode();
EComponentLayer getLayer();
bool getValid();
bool getEnabled();
bool getEnabledInHierarchy();
void setEnabled(bool enabled);
void destroy();
Component(std::string name, Node *node, std::string uuid = "");
virtual void OnAwake() = 0;
virtual void OnEnable() = 0;
virtual void Update(float deltaTime) = 0;
virtual void LateUpdate(float deltaTime) = 0;
virtual void OnDisable() = 0;
virtual void OnDestroy() = 0;
virtual ~Component();
```

## component-register.h

[common/engine/core/component/component-register.h](../../../../engine/core/component/component-register.h)

注册宏与枚举定义见源码及模块Skill。

## component-type.h

[common/engine/core/component/component-type.h](../../../../engine/core/component/component-type.h)

注册宏与枚举定义见源码及模块Skill。
