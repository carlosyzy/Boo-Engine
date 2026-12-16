# UIListView 与 UIListViewItem

头文件 `core/components/ui/ui-list-view/ui-list-view.h`、`ui-list-view-item.h`，注册名分别为 `UIListView`、`UIListViewItem`。

## 挂载结构

先设置根 Node2D 的尺寸，再挂载组件。当前 `_checkNodes` 会自动补齐 `scrollBar`、`bar`、`content` 子节点，并给 `content` 添加 `UIMask`；触摸实际监听 `content`。已有子节点保留尺寸与位置。

## 初始化顺序

1. `onCreateItemCallback(factory)`：工厂每次返回新的 Node2D，显式设置正数尺寸；列表负责挂到 `content` 并补 `UIListViewItem`。
2. `onActivateItemCallback` / `onDeactivateItemCallback`：item 进入/离开视口时回调，参数为 `(UIListViewItem* item, int index)`，用于数据绑定与状态清理。
3. `initListView(dataListSize, startIndex)`：按数据总量初始化，只为可见区域创建 item。

## 布局

默认垂直、从上到下；`setLayout(EUIListViewLayout::Horizontal)` 改为从左到右。固定间距 2，统一 item 尺寸更稳妥。

## 调用示例

见 [Components 输入示例](../examples/input.md)，输出见 [输出说明](../examples/output.md)。易错点见 [踩坑记录](pitfalls.md)。

以 [实现](../../../../engine/core/components/ui/ui-list-view/ui-list-view.cpp) 为准，勿直接照搬旧头文件注释。
