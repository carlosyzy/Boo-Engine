#include "ui-list-view.h"
#include "ui-list-view-item.h"
#include "log.h"
#include "boo.h"
#include "core/scene/node-2d.h"
#include "core/input/input.h"
#include <algorithm>


// 滚动判定容差(像素)
static const float kScrollEpsilon = 0.01f;

namespace Boo
{

	UIListView::UIListView(std::string name, Node *node, std::string uuid)
		: Component(name, node, uuid), _m_ndScrollBar(nullptr), _m_ndBar(nullptr), _m_ndContent(nullptr), _m_layout(EUIListViewLayout::Vertical), _m_dataListSize(0), _m_startIndex(0), _m_onCreateItemFactory(nullptr), _m_onActivateItem(nullptr), _m_onDeactivateItem(nullptr), _m_isDragging(false), _m_touchLastX(0.0f), _m_touchLastY(0.0f), _m_touchStartId(0), _m_touchMoveId(0), _m_touchEndId(0)
	{
		_layer = EComponentLayer::Layer2D;
	}

	UIListView::~UIListView() {}

	void UIListView::OnAwake()
	{
		Component::OnAwake();
		// 检查节点结构，缺失的层级节点自动创建
		_checkNodes();
	}

	void UIListView::OnEnable()
	{
		Component::OnEnable();
		// 组件重新可见：补建不可见期间的item变化，再按当前布局排列。
		_updateItems();
		_updateLayout();
		// 注册content拖动事件
		_registerTouchEvents();
	}

	void UIListView::Update(float deltaTime)
	{
		Component::Update(deltaTime);
	}

	void UIListView::LateUpdate(float deltaTime)
	{
		Component::LateUpdate(deltaTime);
	}

	void UIListView::OnDisable()
	{
		Component::OnDisable();
		// 组件不可见时注销content拖动事件
		_unregisterTouchEvents();
	}

	void UIListView::OnDestroy()
	{
		Component::OnDestroy();
		_unregisterTouchEvents();
	}

	void UIListView::initListView(int dataListSize, int startIndex)
	{
		_m_dataListSize = std::max<int>(0, dataListSize);
		_m_startIndex = _m_dataListSize == 0 ? 0 : std::clamp(startIndex, 0, _m_dataListSize - 1);
		if (!getEnabledInHierarchy())
			return;
		_updateItems();
		_updateLayout();
	}

	void UIListView::onCreateItemCallback(std::function<Node2D *()> factory)
	{
		_m_onCreateItemFactory = factory;
		// 不可见时只记录状态，OnEnable时统一补排
		if (!getEnabledInHierarchy())
			return;
		_updateItems();
		_updateLayout();
	}
	void UIListView::onActivateItemCallback(std::function<void(UIListViewItem *item, int index)> onActivate)
	{
		_m_onActivateItem = onActivate;
	}
	void UIListView::onDeactivateItemCallback(std::function<void(UIListViewItem *item, int index)> onDeactivate)
	{
		_m_onDeactivateItem = onDeactivate;
	}

	// 设置布局类型(默认垂直)：不可见时只记录状态，可见时立即按新布局排列item
	void UIListView::setLayout(EUIListViewLayout layout)
	{
		if (_m_layout == layout)
			return;

		_m_layout = layout;

		// 不可见时只记录状态，OnEnable时统一补排
		if (!getEnabledInHierarchy())
			return;

		_updateItems();
		_updateLayout();
	}

	// 获取或创建子节点：created返回是否为本次新建(新建节点由调用方设置默认属性)
	Node2D *UIListView::_ensureChild(Node2D *parent, const std::string &name, bool &created)
	{
		created = false;
		if (!parent)
			return nullptr;

		Node2D *child = dynamic_cast<Node2D *>(parent->getChildByName(name));
		if (child)
			return child;

		child = new Node2D(name);
		parent->addChild(child);
		created = true;
		return child;
	}

	// 检查并补全节点结构：scrollBar/bar/content(默认不创建item，item由setItem重建)
	void UIListView::_checkNodes()
	{
		Node2D *root = dynamic_cast<Node2D *>(_node);
		if (!root)
		{
			LOGE("[Boo:UIListView]::root node is not Node2D");
			return;
		}

		const Size &rootSize = root->getSize();

		// scrollBar：自动创建时给默认尺寸(12宽)并贴根节点右边缘
		bool created = false;
		_m_ndScrollBar = _ensureChild(root, "scrollBar", created);
		if (_m_ndScrollBar && created)
		{
			_m_ndScrollBar->setAnchor(0.5f, 0.5f);
			_m_ndScrollBar->setPosition(rootSize.getWidth() / 2.0f - 6.0f, 0.0f, 0.0f);
			_m_ndScrollBar->setSize(12.0f, rootSize.getHeight());
		}

		// bar：scrollBar子节点，自动创建时填满scrollBar
		if (_m_ndScrollBar)
		{
			const Size &scrollBarSize = _m_ndScrollBar->getSize();
			_m_ndBar = _ensureChild(_m_ndScrollBar, "bar", created);
			if (_m_ndBar && created)
			{
				_m_ndBar->setAnchor(0.5f, 0.5f);
				_m_ndBar->setPosition(0.0f, 0.0f, 0.0f);
				_m_ndBar->setSize(scrollBarSize.getWidth(), scrollBarSize.getHeight());
			}
		}

		// content：自动创建时默认与根节点同尺寸
		_m_ndContent = _ensureChild(root, "content", created);
		if (_m_ndContent && created)
		{
			_m_ndContent->destroyAllChildren();
			_m_ndContent->setAnchor(0.5f, 0.5f);
			_m_ndContent->setPosition(0.0f, 0.0f, 0.0f);
			_m_ndContent->setSize(rootSize.getWidth(), rootSize.getHeight());
		}
		if (_m_ndContent && !_m_ndContent->getComponent("UIMask"))
			_m_ndContent->addComponent("UIMask");
	}

	// 工厂创建item节点并自动补UIListViewItem组件(挂到content下)
	UIListViewItem *UIListView::_createItem()
	{
		if (!_m_onCreateItemFactory || !_m_ndContent)
		{
			return nullptr;
		}

		Node2D *node = _m_onCreateItemFactory();
		if (!node)
		{
			return nullptr;
		}
		_m_ndContent->addChild(node);
		// item节点必须有UIListViewItem组件(没有则自动添加)
		UIListViewItem *itemComp = _getOrAddItemComponent(node);
		if (itemComp)
		{
			return itemComp;
		}
		else
		{
			node->destroy();
			return nullptr;
		}
	}
	// 重建item：清除content下所有item，再按记录的模版节点重新创建(幂等，可重复调用)
	void UIListView::_updateItems()
	{
		if (!_m_ndContent || !_m_onCreateItemFactory || _m_dataListSize <= 0)
		{
			return;
		}
		float itemWidth = 0.0f;
		float itemHeight = 0.0f;
		if (this->_m_items.size() <= 0)
		{
			UIListViewItem *itemComp = _createItem();
			if (itemComp)
			{
				itemWidth = itemComp->getWidth();
				itemHeight = itemComp->getHeight();
				_m_items.push_back(itemComp);
			}
			else
			{
				LOGE("[Boo:UIListView]::create item failed");
			}
		}
		else
		{
			// 有item,直接获取尺寸
			UIListViewItem *itemComp = _m_items[0];
			if (itemComp)
			{
				itemWidth = itemComp->getWidth();
				itemHeight = itemComp->getHeight();
			}
		}
		if (_m_items.size() <= 0)
		{
			LOGE("[Boo:UIListView]::create item failed");
			return;
		}
		const float viewportLength = _m_layout == EUIListViewLayout::Vertical
										 ? _m_ndContent->getSize().getHeight()
										 : _m_ndContent->getSize().getWidth();
		const float itemLength = _m_layout == EUIListViewLayout::Vertical ? itemHeight : itemWidth;
		if (itemLength <= kScrollEpsilon)
		{
			LOGE("[Boo:UIListView]::item size along scroll axis must be greater than zero");
			return;
		}

		// 一屏可见item，加上首尾各一个缓冲item，避免拖动时露出空白。
		_m_fullItemsNum = static_cast<int>(std::ceil(viewportLength / (itemLength + _m_itemSpacing))) + 2;
		const int remainingDataCount = _m_dataListSize - _m_startIndex;
		int needNum = std::min<int>(_m_fullItemsNum, remainingDataCount);
		for (int i = (int)_m_items.size(); i < needNum; i++)
		{
			UIListViewItem *itemComp = _createItem();
			if (itemComp != nullptr)
			{
				_m_items.push_back(itemComp);
			}
			else
			{
				LOGE("[Boo:UIListView]::create item failed");
			}
		}
	}
	/**
	 * @brief 检查item是在content边界内
	 * @param itemComp item组件
	 * @return true 在content边界内
	 * @return false 在content边界外
	 */
	bool UIListView::_isItemInsideContent(UIListViewItem *itemComp)
	{
		if (!itemComp)
		{
			return false;
		}
		const Size &contentSize = _m_ndContent->getSize();
		float x = itemComp->getX();
		float y = itemComp->getY();
		float w = itemComp->getWidth();
		float h = itemComp->getHeight();
		if (_m_layout == EUIListViewLayout::Vertical)
		{
			if (y - h / 2.0f <= contentSize.getHeight() / 2.0f && y + h / 2.0f >= -contentSize.getHeight() / 2.0f)
			{
				return true;
			}
		}
		else if (_m_layout == EUIListViewLayout::Horizontal)
		{
			// 左边界
			if (x + w / 2.0f >= -contentSize.getWidth() / 2.0f && x - w / 2.0f <= contentSize.getWidth() / 2.0f)
			{
				return true;
			}
		}
		return false;
	}

	// 按布局类型排列content下的item。
	void UIListView::_updateLayout()
	{
		// 节点不可见(含父节点)或组件未激活时不处理
		if (!getEnabledInHierarchy() || !_m_ndContent)
		{
			return;
		}
		if (_m_layout == EUIListViewLayout::Vertical)
		{
			_layoutVerticalItems();
		}
		else
		{
			_layoutHorizontalItems();
		}
	}

	void UIListView::_layoutVerticalItems()
	{
		float top = _m_ndContent->getSize().getHeight() / 2.0f;
		for (size_t i = 0; i < _m_items.size(); ++i)
		{
			UIListViewItem *item = _m_items[i];
			item->setIndex(static_cast<int>(i) + _m_startIndex);
			item->setIsActive(false);
			item->setPosition(0.0f, top - item->getHeight() / 2.0f, 0.0f);
			top -= item->getHeight() + _m_itemSpacing;
		}
		_updateItemsActivation();
	}

	void UIListView::_layoutHorizontalItems()
	{
		float left = -_m_ndContent->getSize().getWidth() / 2.0f;
		for (size_t i = 0; i < _m_items.size(); ++i)
		{
			UIListViewItem *item = _m_items[i];
			item->setIndex(static_cast<int>(i) + _m_startIndex);
			item->setIsActive(false);
			item->setPosition(left + item->getWidth() / 2.0f, 0.0f, 0.0f);
			left += item->getWidth() + _m_itemSpacing;
		}
		_updateItemsActivation();
	}

	void UIListView::_updateItemActivation(UIListViewItem *item)
	{
		const bool isInside = _isItemInsideContent(item);
		if (isInside == item->getIsActive())
			return;

		item->setIsActive(isInside);
		if (isInside && _m_onActivateItem)
			_m_onActivateItem(item, item->getIndex());
		else if (!isInside && _m_onDeactivateItem)
			_m_onDeactivateItem(item, item->getIndex());
	}

	void UIListView::_updateItemsActivation()
	{
		for (UIListViewItem *item : _m_items)
			_updateItemActivation(item);
	}

	// 获取item节点上的UIListViewItem组件，没有则自动添加
	UIListViewItem *UIListView::_getOrAddItemComponent(Node2D *item)
	{
		if (!item)
			return nullptr;

		UIListViewItem *itemComp = dynamic_cast<UIListViewItem *>(item->getComponent("UIListViewItem"));
		if (itemComp)
			return itemComp;

		itemComp = dynamic_cast<UIListViewItem *>(item->addComponent("UIListViewItem"));
		if (!itemComp)
			LOGE("[Boo:UIListView]::add UIListViewItem component failed");
		return itemComp;
	}

	// 注册event节点触摸事件：垂直布局上下拖动/水平布局左右拖动(isIntercept阻止穿透到底层地图)
	void UIListView::_registerTouchEvents()
	{
		if (!_m_ndContent || _m_touchStartId != 0)
			return;

		_m_touchStartId = input->onNodeTouchStart(_m_ndContent, [this](FNodeTouchEvent &event)
												  { this->_onTouchStart(event); }, this);
		_m_touchMoveId = input->onNodeTouchMove(_m_ndContent, [this](FNodeTouchEvent &event)
												{ this->_onTouchMove(event); }, this);
		_m_touchEndId = input->onNodeTouchEnd(_m_ndContent, [this](FNodeTouchEvent &event)
											  { this->_onTouchEnd(event); }, this);
	}

	// 注销event节点触摸事件
	void UIListView::_unregisterTouchEvents()
	{
		if (!_m_ndContent)
			return;

		if (_m_touchStartId != 0)
		{
			input->offNodeTouch(_m_ndContent, _m_touchStartId);
			_m_touchStartId = 0;
		}
		if (_m_touchMoveId != 0)
		{
			input->offNodeTouch(_m_ndContent, _m_touchMoveId);
			_m_touchMoveId = 0;
		}
		if (_m_touchEndId != 0)
		{
			input->offNodeTouch(_m_ndContent, _m_touchEndId);
			_m_touchEndId = 0;
		}
	}
	// 所有item沿布局轴平移delta(垂直改y/水平改x)，content位置不动
	void UIListView::_scrollItems(float delta)
	{
		if (_m_layout == EUIListViewLayout::Vertical)
			_scrollVerticalItems(delta);
		else
			_scrollHorizontalItems(delta);
	}

	void UIListView::_scrollVerticalItems(float delta)
	{
		for (UIListViewItem *item : _m_items)
			item->setPosition(item->getX(), item->getY() + delta, 0.0f);
		_updateItemsActivation();
		_recycleVerticalItems(delta);
		_updateItemsActivation();
	}

	void UIListView::_scrollHorizontalItems(float delta)
	{
		for (UIListViewItem *item : _m_items)
			item->setPosition(item->getX() + delta, item->getY(), 0.0f);
		_updateItemsActivation();
		_recycleHorizontalItems(delta);
		_updateItemsActivation();
	}

	void UIListView::_recycleVerticalItems(float delta)
	{
		if (delta > 0.0f)
		{
			UIListViewItem *last = _m_items.back();
			if (!_isItemInsideContent(last) || last->getIndex() >= _m_dataListSize - 1)
				return;
			UIListViewItem *item = _isItemInsideContent(_m_items.front()) ? _createItem() : _m_items.front();
			if (!item)
				return;
			if (item == _m_items.front())
			{
				_m_items.erase(_m_items.begin());
			}
			_m_items.push_back(item);
			item->setPosition(last->getX(), last->getY() - item->getHeight() - _m_itemSpacing, 0.0f);
			item->setIndex(last->getIndex() + 1);
			item->setIsActive(false);
		}
		else
		{
			UIListViewItem *first = _m_items.front();
			if (!_isItemInsideContent(first) || first->getIndex() <= 0)
				return;
			UIListViewItem *item = _isItemInsideContent(_m_items.back()) ? _createItem() : _m_items.back();
			if (!item)
				return;
			if (item == _m_items.back())
			{
				_m_items.pop_back();
			}
			_m_items.insert(_m_items.begin(), item);
			item->setPosition(first->getX(), first->getY() + item->getHeight() + _m_itemSpacing, 0.0f);
			item->setIndex(first->getIndex() - 1);
			item->setIsActive(false);
		}
	}

	void UIListView::_recycleHorizontalItems(float delta)
	{
		// 水平布局的索引从左向右递增，因此复用方向与垂直布局相反。
		if (delta < 0.0f)
		{
			UIListViewItem *last = _m_items.back();
			if (!_isItemInsideContent(last) || last->getIndex() >= _m_dataListSize - 1)
				return;
			UIListViewItem *item = _isItemInsideContent(_m_items.front()) ? _createItem() : _m_items.front();
			if (!item)
				return;
			if (item == _m_items.front())
			{
				_m_items.erase(_m_items.begin());
			}
			_m_items.push_back(item);
			item->setPosition(last->getX() + last->getWidth() / 2.0f + item->getWidth() / 2.0f + _m_itemSpacing, last->getY(), 0.0f);
			item->setIndex(last->getIndex() + 1);
			item->setIsActive(false);
		}
		else
		{
			UIListViewItem *first = _m_items.front();
			if (!_isItemInsideContent(first) || first->getIndex() <= 0)
				return;
			UIListViewItem *item = _isItemInsideContent(_m_items.back()) ? _createItem() : _m_items.back();
			if (!item)
				return;
			if (item == _m_items.back())
			{
				_m_items.pop_back();
			}
			_m_items.insert(_m_items.begin(), item);
			item->setPosition(first->getX() - first->getWidth() / 2.0f - item->getWidth() / 2.0f - _m_itemSpacing, first->getY(), 0.0f);
			item->setIndex(first->getIndex() - 1);
			item->setIsActive(false);
		}
	}
	// 按下：记录触摸点(增量基准)
	void UIListView::_onTouchStart(FNodeTouchEvent &event)
	{
		_m_isDragging = true;
		_m_touchLastX = event.x;
		_m_touchLastY = event.y;
		event.isIntercept = false;
	}

	// 移动：按布局轴增量拖动item(垂直改y/水平改x)，随后做循环复用补位与钳制
	void UIListView::_onTouchMove(FNodeTouchEvent &event)
	{
		if (!_m_isDragging || !_m_ndContent || _m_items.empty())
			return;

		// // 布局轴增量(event为父节点本地坐标，两事件差值即增量)
		float delta = (_m_layout == EUIListViewLayout::Vertical)
						  ? (event.y - _m_touchLastY)
						  : (event.x - _m_touchLastX);
		_m_touchLastX = event.x;
		_m_touchLastY = event.y;
		if (delta == 0.0f)
		{
			return;
		}
		_scrollItems(delta);
	}

	// 松开：结束拖动
	void UIListView::_onTouchEnd(FNodeTouchEvent &event)
	{
		_m_isDragging = false;
	}

} // namespace Boo
