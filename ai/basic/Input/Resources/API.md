# Input API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## input.h

[common/engine/core/input/input.h](../../../../engine/core/input/input.h)

```cpp
Input();
void init();
uint64_t onMouseScroll(std::function<void(FInputScrollEvent &)> func);
uint64_t onTouchpadScroll(std::function<void(FInputScrollEvent &)> func);
void offMouseScroll(uint64_t id);
void offTouchpadScroll(uint64_t id);
uint64_t onMouseDown(std::function<void(FInputMouseEvent &)> func);
uint64_t onMouseUp(std::function<void(FInputMouseEvent &)> func);
uint64_t onMouseMove(std::function<void(FInputMouseEvent &)> func);
void offMouse(uint64_t id);
uint64_t onNodeTouchStart(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component* target, bool isIntercept = false);
uint64_t onNodeTouchMove(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component* target, bool isIntercept = false);
uint64_t onNodeTouchEnd(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component* target, bool isIntercept = false);
void offNodeTouch(Node2D *node, uint64_t id);
void offAllNodeTouch(Node2D *node);
~Input();
```

## input-type.h

[common/engine/core/input/input-type.h](../../../../engine/core/input/input-type.h)

注册宏与枚举定义见源码及模块Skill。

## ui-input-event-intercept.h

[common/engine/core/components/ui/ui-input-event-intercept.h](../../../../engine/core/components/ui/ui-input-event-intercept.h)

```cpp
UIInputEventIntercept(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void OnDisable() override;
void OnDestroy() override;
~UIInputEventIntercept() override;
```
