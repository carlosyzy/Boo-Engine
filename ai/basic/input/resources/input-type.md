# 事件结构

[engine/core/input/input-type.h](../../../../engine/core/input/input-type.h)

## 节点触摸事件

回调类型为 `std::function<void(FNodeTouchEvent&)>`。

```cpp
struct FNodeTouchEvent
{
    /**
     * @brief UI坐标X
     */
    float x;
    /**
     * @brief UI坐标Y
     */
    float y;
    /**
     * @brief UI世界坐标X
     */
    float worldX;
    /**
     * @brief UI世界坐标Y
     */
    float worldY;
    /*
    * 是否在区域范围内
    */
    bool isIn;
};
```

- `x` / `y`：触摸点换算到节点局部坐标系的值。
- `worldX` / `worldY`：触摸点在 UI 设计坐标系下的值。
- `isIn`：按下、移动、抬起时都表示当前触摸点是否在这个节点的区域内。拖动过程中手指移出节点，`isIn` 为 `false`，移动和抬起回调仍会触发。

事件对象由引擎在回调期间提供，引用只在回调执行期间有效。

## 鼠标与滚轮事件

```cpp
struct FInputScrollEvent
{
    int id;
    float offsetX;
    float offsetY;
};
struct FInputMouseEvent
{
    int id;
    /**
     * @brief 鼠标按钮 0: 左键 1: 右键 2: 中键
     */
    int button;
    /**
     * @brief 按键修饰符 0:无 1:Shift 2:Ctrl 3:Alt
     */
    int mods;
    /**
     * @brief 鼠标X坐标
     */
    float x;
    /**
     * @brief 鼠标Y坐标
     */
    float y;
};
```

- `FInputScrollEvent`：`offsetX` / `offsetY` 为滚动偏移量。
- `FInputMouseEvent`：`button` / `mods` 为触发时的鼠标按键和修饰键，`x` / `y` 为相对窗口中心的逻辑坐标。`onMouseDown` / `onMouseUp` / `onMouseMove` 注册的回调当前版本不会被触发。

引擎内部使用的结构，业务不要引用：

```cpp
struct FInputScrollStruct;        // 滚轮监听记录
struct FInputMouseStruct;         // 鼠标监听记录
struct FNodeTouchEventStruct;     // 单个阶段的事件对象与回调表
struct FNodeTouchStruct;          // 单个节点的三个阶段记录
```
