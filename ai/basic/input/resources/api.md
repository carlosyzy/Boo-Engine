# Input API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

UIInputEventIntercept 的声明见 [components](../../components/resources/ui-input-event-intercept.md)。

## input.h

[engine/core/input/input.h](../../../../engine/core/input/input.h)

```cpp
Input();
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

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void _emitMouseButton(int button, int action, int mods);
void _emitMouseMove(double xpos, double ypos);
void _emitScroll(double xoffset, double yoffset);
void _emitMouseScroll(double xoffset, double yoffset);
void _emitTouchpadScroll(double xoffset, double yoffset);
void _emitKey(int key, int scancode, int action, int mods);
void _emitTouch(int action, float x, float y);
```
