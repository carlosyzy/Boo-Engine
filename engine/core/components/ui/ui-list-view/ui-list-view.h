#ifndef UI_LIST_VIEW_H
#define UI_LIST_VIEW_H

#include "core/component/component.h"
#include "core/component/component-register.h"
#include <string>
#include <vector>
#include <functional>


namespace Boo
{
    class Node;
    class Node2D;
    struct FNodeTouchEvent;
    class UIListViewItem;

/**
 * @brief 列表布局类型
 */
enum class EUIListViewLayout
{
    /**
     * @brief 垂直布局(默认)：item在content内从上到下排列
     */
    Vertical,
    /**
     * @brief 水平布局：item在content内从左到右排列
     */
    Horizontal,
};

/**
 * @brief 列表显示组件(项目公共组件)
 * 节点结构要求(OnAwake检查，缺失的层级节点自动创建，已有节点保留原设置)：
 *   根节点(组件挂载)
 *     scrollBar   滚动条(自动创建时默认贴根节点右边缘)
 *       bar       滚动条滑块(自动创建时默认填满scrollBar)
 *     content     内容容器(自动创建时默认与根节点同尺寸，默认不创建item)
 *       item      列表项(由工厂创建，节点上自动补UIListViewItem组件记录复用时的实际数据索引)
 *     event       触摸事件节点(content同级，自动创建时与根节点同尺寸，触摸事件监听此节点)
 * initListView/onCreateItemCallback：按需创建可见区域及缓冲区所需的item，再按当前布局排列；
 * 组件不可见(含父节点)时只记录状态，
 * OnEnable(重新可见)时统一updateItems补建+_updateLayout补排
 * 布局排列：垂直从上到下/水平从左到右，保留item自身尺寸，间距固定2px
 * 拖动滚动：移动content内的item(非content本身)，完全滑出视口的item循环复用到另一端(更新index)。
 * 暂不处理滚动超出数据边界后的表现。
 */
class UIListView : public Component
{
public:
    UIListView(std::string name, Node *node, std::string uuid = "");
    ~UIListView() override;

    void OnAwake() override;
    void OnEnable() override;
    void Update(float deltaTime) override;
    void LateUpdate(float deltaTime) override;
    void OnDisable() override;
    void OnDestroy() override;
    /**
     * @brief 初始化列表视图：设置数据列表大小、起始索引、item创建工厂、激活/失活回调
     */
    void initListView(int dataListSize,int startIndex);
    /**
     * @brief 设置item创建工厂：用于按数据列表创建item
     */
    void onCreateItemCallback(std::function<Node2D*()> factory);
    /**
     * @brief 设置item激活回调：用于处理item被点击事件
     */
    void onActivateItemCallback(std::function<void(UIListViewItem* item,int index)> onActivate);
    /**
     * @brief 设置item失活回调：用于处理item被点击事件
     */
    void onDeactivateItemCallback(std::function<void(UIListViewItem* item,int index)> onDeactivate);
    /**
     * @brief 设置布局类型(默认垂直)：不可见时只记录状态，可见时立即按新布局排列item
     */
    void setLayout(EUIListViewLayout layout);

    /**
     * @brief 获取当前布局类型
     */
    EUIListViewLayout getLayout() const { return _m_layout; }

private:
    Node2D *_ensureChild(Node2D *parent, const std::string &name, bool &created); // 获取或创建子节点
    void _checkNodes();                                                                     // 检查并补全节点结构(scrollBar/bar/content/event，默认不创建item)

    float _m_itemSpacing = 2.0f; // item间距
    int _m_fullItemsNum = 0;
    UIListViewItem *_createItem();       // 工厂创建item节点并自动补UIListViewItem组件(挂到content下)
    void _updateItems();
    void _updateLayout(); // 按布局类型排列content下的item
    void _layoutVerticalItems();
    void _layoutHorizontalItems();
    bool _isItemInsideContent(UIListViewItem *itemComp); // 检查item是否在content内
    void _updateItemActivation(UIListViewItem *item);
    void _updateItemsActivation();


    UIListViewItem *_getOrAddItemComponent(Node2D *item); // 获取item节点上的UIListViewItem组件，没有则自动添加
    void _registerTouchEvents();   // 注册event节点触摸事件(拖动滚动：垂直上下拖/水平左右拖)
    void _unregisterTouchEvents(); // 注销event节点触摸事件
    void _onTouchStart(FNodeTouchEvent &event); // 按下：记录触摸点(增量基准)
    void _onTouchMove(FNodeTouchEvent &event);  // 移动：按布局轴拖动item并做循环复用
    void _onTouchEnd(FNodeTouchEvent &event);   // 松开：结束拖动
    void _scrollItems(float delta);      // 所有item沿布局轴平移delta，content位置不动
    void _scrollVerticalItems(float delta);
    void _scrollHorizontalItems(float delta);
    void _recycleVerticalItems(float delta);
    void _recycleHorizontalItems(float delta);

    Node2D *_m_ndScrollBar;  // 滚动条
    Node2D *_m_ndBar;        // 滚动条滑块
    Node2D *_m_ndContent;    // 内容容器
    EUIListViewLayout _m_layout;  // 布局类型(默认垂直)
    int _m_dataListSize;        // 数据列表大小
    int _m_startIndex;          // 起始索引
    std::vector<UIListViewItem*> _m_items; // item列表(存储item节点上的UIListViewItem组件，记录复用时的实际数据索引)
    std::function<Node2D*()> _m_onCreateItemFactory; // item创建工厂
    std::function<void(UIListViewItem* item,int index)> _m_onActivateItem; // item激活回调
    std::function<void(UIListViewItem* item,int index)> _m_onDeactivateItem; // item失活回调

    // item拖动滚动状态(移动item而非content)
    bool _m_isDragging;       // 拖动中
    float _m_touchLastX;      // 最近一次触摸x(父节点本地坐标，用于取增量)
    float _m_touchLastY;      // 最近一次触摸y
    uint64_t _m_touchStartId; // event节点触摸按下监听ID
    uint64_t _m_touchMoveId;  // event节点触摸移动监听ID
    uint64_t _m_touchEndId;   // event节点触摸松开监听ID
};

REGISTER_COMPONENT(UIListView, "UIListView")

} // namespace Boo

#endif // UI_LIST_VIEW_H
