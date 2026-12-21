#include "ui-list-view-item.h"
#include "core/scene/node-2d.h"

namespace Boo
{

UIListViewItem::UIListViewItem(std::string name, Node *node, std::string uuid)
	: Component(name, node, uuid), _node2d(static_cast<Node2D*>(node)), _m_isActive(false), _m_index(0)
{
	_layer = EComponentLayer::Layer2D;
}

UIListViewItem::~UIListViewItem() {}

void UIListViewItem::OnAwake() { Component::OnAwake(); }
void UIListViewItem::OnEnable() { Component::OnEnable(); }
void UIListViewItem::Update(float deltaTime) { Component::Update(deltaTime); }
void UIListViewItem::LateUpdate(float deltaTime) { Component::LateUpdate(deltaTime); }
void UIListViewItem::OnDisable() { Component::OnDisable(); }
void UIListViewItem::OnDestroy() { Component::OnDestroy(); }

// 设置item当前对应的数据索引(item循环复用时由UIListView更新)
void UIListViewItem::setIndex(int index)
{
	_m_index = index;
}
// 获取item当前对应的数据索引
int UIListViewItem::getIndex()
{
	return _m_index;
}
// 获取item宽度
float UIListViewItem::getWidth()
{
	return _node2d->getSize().getWidth();
}
// 获取item高度
float UIListViewItem::getHeight()
{
	return _node2d->getSize().getHeight();
}
// 设置item是否当前激活在列表中
void UIListViewItem::setIsActive(bool isActive)
{
	_m_isActive = isActive;
}
// 获取item是否当前激活在列表中
bool UIListViewItem::getIsActive()
{
	return _m_isActive;
}
// 设置item位置
void UIListViewItem::setPosition(float x, float y, float z)
{
	_node2d->setPosition(x, y, z);
}
// 获取itemx坐标
float UIListViewItem::getX()
{
	return _node2d->getPosition().getX();
}
// 获取itemy坐标
float UIListViewItem::getY()
{
	return _node2d->getPosition().getY();
}

} // namespace Boo
