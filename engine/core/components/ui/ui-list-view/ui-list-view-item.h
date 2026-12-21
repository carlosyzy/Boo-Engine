#ifndef UI_LIST_VIEW_ITEM_H
#define UI_LIST_VIEW_ITEM_H

#include "core/component/component.h"
#include "core/component/component-register.h"
#include <string>

/**
 * @brief 列表项组件(项目公共组件)
 * 挂载在UIListView的item节点上(由UIListView在item创建时自动补全，无需手动添加)，
 * 记录当前item对应的数据索引；item节点循环复用时由UIListView更新实际index，
 * 业务侧可通过item节点getComponent("UIListViewItem")查询当前展示的数据索引
 */
namespace Boo
{
    class Node2D;

class UIListViewItem : public Component
{
public:
    UIListViewItem(std::string name, Node *node, std::string uuid = "");
    ~UIListViewItem() override;

    void OnAwake() override;
    void OnEnable() override;
    void Update(float deltaTime) override;
    void LateUpdate(float deltaTime) override;
    void OnDisable() override;
    void OnDestroy() override;

    /**
     * @brief 设置item当前对应的数据索引(item循环复用时由UIListView更新)
     */
    void setIndex(int index);

    /**
     * @brief 获取item当前对应的数据索引
     */
    int getIndex();
    /**
     * @brief 获取item宽度
     */
    float getWidth();
    /**
     * @brief 获取item高度
     */
    float getHeight();
    /**
     * @brief 设置item是否当前激活在列表中
     */
    void setIsActive(bool isActive);
    /**
     * @brief 获取item是否当前激活在列表中
     */
    bool getIsActive();

    void setPosition(float x, float y, float z);
    float getX();
    float getY();

private:
    /**
     * @brief item节点
     */
    Node2D *_node2d;
    bool _m_isActive; // item是否当前激活在列表中
    int _m_index; // item当前对应的数据索引(复用时更新)
};

REGISTER_COMPONENT(UIListViewItem, "UIListViewItem")

} // namespace Boo

#endif // UI_LIST_VIEW_ITEM_H
