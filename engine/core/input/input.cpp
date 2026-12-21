#include "input.h"
#include <cmath>
#include "boo.h"
#include "log.h"
#include "core/game.h"
#include "core/scene/node.h"
#include "core/scene/node-2d.h"
#include "core/scene/scene.h"
#include "core/screen/screen.h"
#include "core/math/mat4.h"
#include "core/math/vec3.h"
#include "core/private/object-datas.h"

namespace Boo
{

	Input::Input() : _cursorX(0.0), _cursorY(0.0), _inputId(0)
	{
	}
	/**
	 * @brief 鼠标按钮事件
	 * @param button 鼠标按钮 0: 左键 1: 右键 2: 中键
	 * @param action 事件动作 0:抬起 1:按下 99:松开
	 * @param mods 按键修饰符
	 */
	void Input::_emitMouseButton(int button, int action, int mods)
	{
		float logicalWidth = screen->getLogicalWidth();
		float logicalHeight = screen->getLogicalHeight();
		this->_mouseButton = button;
		this->_mouseMods = mods;
		if (this->_cursorX < -logicalWidth / 2.0 || this->_cursorX > logicalWidth / 2.0)
		{
			return;
		}
		if (this->_cursorY < -logicalHeight / 2.0 || this->_cursorY > logicalHeight / 2.0)
		{
			return;
		}
		if (action == 1)
		{
			// this->_emitInputMouseDown();
			if (this->_mouseButton == 0)
			{
				this->_emitNodeTouchStart();
			}
		}
		else if (action == 0)
		{
			// 触摸板释放事件
			// this->_emitInputMouseUp();
			if (this->_mouseButton == 0)
			{
				this->_emitNodeTouchEnd();
			}
		}
	}
	/**
	 * @brief 鼠标移动事件
	 * @param xpos 鼠标X坐标
	 * @param ypos 鼠标Y坐标
	 */
	void Input::_emitMouseMove(double xpos, double ypos)
	{
		float logicalWidth = screen->getLogicalWidth();
		float logicalHeight = screen->getLogicalHeight();
		this->_cursorX = xpos - logicalWidth / 2.0;
		this->_cursorY = logicalHeight / 2.0 - ypos;
		if (this->_cursorX < -logicalWidth / 2.0 || this->_cursorX > logicalWidth / 2.0)
		{
			return;
		}
		if (this->_cursorY < -logicalHeight / 2.0 || this->_cursorY > logicalHeight / 2.0)
		{
			return;
		}
		const Mat4 &fitMatrix = screen->getLogicalFitDesignMatrix();
		this->_uiCursorX = this->_cursorX * fitMatrix.getM0();
		this->_uiCursorY = this->_cursorY * fitMatrix.getM5();
		// 触摸板移动事件
		this->_emitNodeTouchMove();
	}
	/**
	 * @brief 滚动事件
	 * @param xoffset 滚动X偏移量
	 * @param yoffset 滚动Y偏移量
	 */
	void Input::_emitScroll(double xoffset, double yoffset)
	{
		if (xoffset == 0 && yoffset - std::floor(yoffset) == 0)
		{
			this->_emitMouseScroll(xoffset, yoffset);
		}
		else
		{
			this->_emitTouchpadScroll(xoffset, yoffset);
		}
	}
	/**
	 * @brief 键盘事件
	 * @param key 键盘键值
	 * @param scancode 键盘扫描码
	 * @param action 键盘操作 0:抬起 1:按下
	 * @param mods 键盘修饰键 0:无 1:Shift 2:Ctrl 3:Alt
	 */
	void Input::_emitKey(int key, int scancode, int action, int mods)
	{
	}
	/**
	 * @brief 触摸事件
	 * @param action 触摸操作 0:按下, 1:抬起, 2:移动, 3:取消
	 * @param x 触摸X坐标
	 * @param y 触摸Y坐标
	 */
	void Input::_emitTouch(int action, float x, float y)
	{
		float logicalWidth = screen->getLogicalWidth();
		float logicalHeight = screen->getLogicalHeight();
		//		LOGI("Input::_emitTouch  logicalWidth: %f, logicalHeight: %f", logicalWidth, logicalHeight);
		this->_cursorX = x - logicalWidth / 2.0;
		this->_cursorY = logicalHeight / 2.0 - y;
		if (this->_cursorX < -logicalWidth / 2.0 || this->_cursorX > logicalWidth / 2.0)
		{
			return;
		}
		if (this->_cursorY < -logicalHeight / 2.0 || this->_cursorY > logicalHeight / 2.0)
		{
			return;
		}
		//		LOGI("Input::_emitTouch  action: %d, x: %f, y: %f", action,this->_cursorX, this->_cursorY);

		const Mat4 &fitMatrix = screen->getLogicalFitDesignMatrix();
		this->_uiCursorX = this->_cursorX * fitMatrix.getM0();
		this->_uiCursorY = this->_cursorY * fitMatrix.getM5();
		//		LOGI("Input::_emitTouch  uiCursorX: %f, uiCursorY: %f", this->_uiCursorX, this->_uiCursorY);
		if (action == 0)
		{
			this->_emitNodeTouchStart();
		}
		else if (action == 1)
		{
			this->_emitNodeTouchEnd();
		}
		else if (action == 2)
		{
			this->_emitNodeTouchMove();
		}
		else if (action == 3)
		{
		}
	}

	void Input::_emitInputMouseDown()
	{
		// 鼠标按下事件
		for (auto &[id, scrollStruct] : this->_mouseButtonMap)
		{
			if (scrollStruct.type == 1)
			{
				scrollStruct.event.button = this->_mouseButton;
				scrollStruct.event.mods = this->_mouseMods;
				scrollStruct.event.x = this->_cursorX;
				scrollStruct.event.y = this->_cursorY;
				scrollStruct.func(scrollStruct.event);
			}
		}
	}
	void Input::_emitInputMouseUp()
	{
		// 鼠标释放事件
		for (auto &[id, scrollStruct] : this->_mouseButtonMap)
		{
			if (scrollStruct.type == 0)
			{
				scrollStruct.event.button = this->_mouseButton;
				scrollStruct.event.mods = this->_mouseMods;
				scrollStruct.event.x = this->_cursorX;
				scrollStruct.event.y = this->_cursorY;
				scrollStruct.func(scrollStruct.event);
			}
		}
	}
	void Input::_emitInputMouseMove()
	{
		// 鼠标移动事件
		for (auto &[id, scrollStruct] : this->_mouseButtonMap)
		{
			if (scrollStruct.type == 2)
			{
				scrollStruct.event.button = this->_mouseButton;
				scrollStruct.event.mods = this->_mouseMods;
				scrollStruct.event.x = this->_cursorX;
				scrollStruct.event.y = this->_cursorY;
				scrollStruct.func(scrollStruct.event);
			}
		}
	}
	void Input::_emitMouseScroll(double xoffset, double yoffset)
	{
		for (auto &[id, scrollStruct] : this->_mouseScrollMap)
		{
			scrollStruct.event.offsetX = xoffset;
			scrollStruct.event.offsetY = yoffset;
			scrollStruct.func(scrollStruct.event);
		}
	}
	void Input::_emitTouchpadScroll(double xoffset, double yoffset)
	{
		for (auto &[id, scrollStruct] : this->_touchpadScrollMap)
		{
			scrollStruct.event.offsetX = xoffset;
			scrollStruct.event.offsetY = yoffset;
			scrollStruct.func(scrollStruct.event);
		}
	}
	void Input::_disposeInputNode(Node2D *node, std::vector<Node2D *> &nodes, bool isStart)
	{
		// 触摸板事件处理
		Node2D *node2d = dynamic_cast<Node2D *>(node);
		if (node2d != nullptr && node2d->getActive())
		{
			if (isStart)
			{
				if ((node2d->inHitMask(this->_uiCursorX, this->_uiCursorY)))
				{
					nodes.push_back(node2d);
					for (auto &child : node2d->getChildren())
					{
						this->_disposeInputNode(dynamic_cast<Node2D *>(child), nodes, isStart);
					}
				}
			}
			else
			{
				nodes.push_back(node2d);
				for (auto &child : node2d->getChildren())
				{
					this->_disposeInputNode(dynamic_cast<Node2D *>(child), nodes, isStart);
				}
			}
		}
	}
	void Input::_emitNodeTouchStart()
	{
		// 触摸板按下事件
		Scene *scene = game->getScene();
		Node2D *root = scene->getRoot2D();
		std::vector<Node2D *> nodes;
		this->_disposeInputNode(root, nodes, true);
		// 反向遍历，处理事件
		for (int i = nodes.size() - 1; i >= 0; i--)
		{
			Node2D *node2d = nodes[i];
			const std::string &nodeUuid = node2d->getUuid();

			bool isIn = node2d->inHitOnNode(this->_uiCursorX, this->_uiCursorY);
			if (!isIn)
			{
				// 没有命中当前节点,跳过
				continue;
			}
			auto [it, inserted] = this->_nodeTouchMap.try_emplace(nodeUuid);
			if (inserted)
			{
				it->second.targetUUID = nodeUuid;
				it->second.node = node2d;
			}
			FNodeTouchStruct &inputStartStruct = it->second;
			inputStartStruct.isTouch = true;
			FNodeTouchEventStruct &touchStartEvent = inputStartStruct.touchStartEvent;
			if (touchStartEvent.funcs.empty())
			{
				// 当前节点未绑定按下事件,跳过
				continue;
			}
			Vec3 worldPos(this->_uiCursorX, this->_uiCursorY, 1.0f);
			const Mat4 &worldMat = node2d->getWorldMatrix();
			Mat4 localMat;
			Mat4::inverse(worldMat, localMat);
			Vec3 localPos;
			Mat4::multiplyVec3(localMat, worldPos, localPos);
			touchStartEvent.event.x = localPos.getX();
			touchStartEvent.event.y = localPos.getY();
			touchStartEvent.event.worldX = this->_uiCursorX;
			touchStartEvent.event.worldY = this->_uiCursorY;
			touchStartEvent.event.isIn = isIn;
			for (auto &[id, func] : touchStartEvent.funcs)
			{
				func(touchStartEvent.event);
			}
			if (touchStartEvent.isIntercept)
			{
				break;
			}
		}
	}
	void Input::_emitNodeTouchMove()
	{
		// 触摸板移动事件
		Scene *scene = game->getScene();
		Node2D *root = scene->getRoot2D();
		std::vector<Node2D *> nodes;
		this->_disposeInputNode(root, nodes);
		// 反向遍历，处理事件
		for (int i = nodes.size() - 1; i >= 0; i--)
		{
			Node2D *node2d = nodes[i];
			const std::string &nodeUuid = node2d->getUuid();
			auto it = this->_nodeTouchMap.find(nodeUuid);
			if (it == this->_nodeTouchMap.end())
			{
				// 当前节点未绑定移动事件,跳过
				continue;
			}
			FNodeTouchStruct &inputStruct = it->second;
			if (!inputStruct.isTouch)
			{
				// 当前节点未按下,跳过
				continue;
			}
			FNodeTouchEventStruct &touchMoveEvent = inputStruct.touchMoveEvent;
			if (touchMoveEvent.funcs.empty())
			{
				// 当前节点未绑定移动事件,跳过
				continue;
			}
			bool isIn = node2d->inHitOnNode(this->_uiCursorX, this->_uiCursorY);
			Vec3 worldPos(this->_uiCursorX, this->_uiCursorY, 1.0f);
			const Mat4 &worldMat = node2d->getWorldMatrix();
			Mat4 localMat;
			Mat4::inverse(worldMat, localMat);
			Vec3 localPos;
			Mat4::multiplyVec3(localMat, worldPos, localPos);
			touchMoveEvent.event.x = localPos.getX();
			touchMoveEvent.event.y = localPos.getY();
			touchMoveEvent.event.worldX = this->_uiCursorX;
			touchMoveEvent.event.worldY = this->_uiCursorY;
			touchMoveEvent.event.isIn = isIn;
			for (auto &[id, func] : touchMoveEvent.funcs)
			{
				func(touchMoveEvent.event);
			}
			if (touchMoveEvent.isIntercept)
			{
				break;
			}
		}
	}
	void Input::_emitNodeTouchEnd()
	{
		// 触摸板释放事件
		Scene *scene = game->getScene();
		Node2D *root = scene->getRoot2D();
		std::vector<Node2D *> nodes;
		this->_disposeInputNode(root, nodes);
		// 反向遍历，处理事件
		for (int i = nodes.size() - 1; i >= 0; i--)
		{
			Node2D *node2d = nodes[i];
			const std::string &nodeUuid = node2d->getUuid();
			auto it = this->_nodeTouchMap.find(nodeUuid);
			if (it == this->_nodeTouchMap.end())
			{
				// 当前节点未绑定移动事件,跳过
				continue;
			}
			FNodeTouchStruct &inputStruct = it->second;
			if (!inputStruct.isTouch)
			{
				// 当前节点未按下,跳过
				continue;
			}
			FNodeTouchEventStruct &touchEndEvent = inputStruct.touchEndEvent;
			if (touchEndEvent.funcs.empty())
			{
				// 当前节点未绑定释放事件,跳过
				continue;
			}
			bool isIn = node2d->inHitOnNode(this->_uiCursorX, this->_uiCursorY);
			Vec3 worldPos(this->_uiCursorX, this->_uiCursorY, 1.0f);
			const Mat4 &worldMat = node2d->getWorldMatrix();
			Mat4 localMat;
			Mat4::inverse(worldMat, localMat);
			Vec3 localPos;
			Mat4::multiplyVec3(localMat, worldPos, localPos);
			touchEndEvent.event.x = localPos.getX();
			touchEndEvent.event.y = localPos.getY();
			touchEndEvent.event.worldX = this->_uiCursorX;
			touchEndEvent.event.worldY = this->_uiCursorY;
			touchEndEvent.event.isIn = isIn;
			for (auto &[id, func] : touchEndEvent.funcs)
			{
				func(touchEndEvent.event);
			}
			if (touchEndEvent.isIntercept)
			{
				break;
			}
		}
		for (auto &[id, inputStruct] : this->_nodeTouchMap)
		{
			inputStruct.isTouch = false;
		}
	}
	uint64_t Input::onMouseScroll(std::function<void(FInputScrollEvent &)> func)
	{
		uint64_t id = ++this->_inputId;
		FInputScrollEvent event;
		event.id = id;
		event.offsetX = 0;
		event.offsetY = 0;
		FInputScrollStruct scrollStruct;
		scrollStruct.func = func;
		scrollStruct.id = id;
		scrollStruct.event = event;
		this->_mouseScrollMap[id] = scrollStruct;
		return id;
	}
	uint64_t Input::onTouchpadScroll(std::function<void(FInputScrollEvent &)> func)
	{
		uint64_t id = ++this->_inputId;
		FInputScrollEvent event;
		event.id = id;
		event.offsetX = 0;
		event.offsetY = 0;
		FInputScrollStruct scrollStruct;
		scrollStruct.func = func;
		scrollStruct.id = id;
		scrollStruct.event = event;
		this->_touchpadScrollMap[id] = scrollStruct;
		return id;
	}
	void Input::offMouseScroll(uint64_t id)
	{
		this->_mouseScrollMap.erase(id);
	}
	void Input::offTouchpadScroll(uint64_t id)
	{
		this->_touchpadScrollMap.erase(id);
	}

	uint64_t Input::onMouseDown(std::function<void(FInputMouseEvent &)> func)
	{
		uint64_t id = ++this->_inputId;
		FInputMouseEvent event;
		event.id = id;
		event.button = 0;
		event.mods = 0;
		event.x = 0;
		event.y = 0;
		FInputMouseStruct buttonStruct;
		buttonStruct.func = func;
		buttonStruct.id = id;
		buttonStruct.event = event;
		buttonStruct.type = 1;
		this->_mouseButtonMap[id] = buttonStruct;
		return id;
	}
	uint64_t Input::onMouseUp(std::function<void(FInputMouseEvent &)> func)
	{
		uint64_t id = ++this->_inputId;
		FInputMouseEvent event;
		event.id = id;
		event.button = 0;
		event.mods = 0;
		event.x = 0;
		event.y = 0;
		FInputMouseStruct buttonStruct;
		buttonStruct.func = func;
		buttonStruct.id = id;
		buttonStruct.event = event;
		buttonStruct.type = 0;
		this->_mouseButtonMap[id] = buttonStruct;
		return id;
	}
	uint64_t Input::onMouseMove(std::function<void(FInputMouseEvent &)> func)
	{
		uint64_t id = ++this->_inputId;
		FInputMouseEvent event;
		event.id = id;
		event.button = 0;
		event.mods = 0;
		event.x = 0;
		event.y = 0;
		FInputMouseStruct buttonStruct;
		buttonStruct.func = func;
		buttonStruct.id = id;
		buttonStruct.type = 2;
		buttonStruct.event = event;
		this->_mouseButtonMap[id] = buttonStruct;
		return id;
	}
	/**
	 * @brief 注销鼠标按下事件
	 * @param id 输入事件ID
	 */
	void Input::offMouse(uint64_t id)
	{
		this->_mouseButtonMap.erase(id);
	}
	uint64_t Input::onNodeTouchStart(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component *target, bool isIntercept)
	{
		if (node == nullptr)
		{
			return 0;
		}
		uint64_t id = ++this->_inputId;
		const std::string &nodeUuid = node->getUuid();
		auto [it, inserted] = this->_nodeTouchMap.try_emplace(nodeUuid);
		if (inserted)
		{
			it->second.targetUUID = nodeUuid;
			it->second.node = node;
		}
		FNodeTouchStruct &inputStartStruct = it->second;
		FNodeTouchEventStruct &touchStartEvent = inputStartStruct.touchStartEvent;
		touchStartEvent.isIntercept = isIntercept;

		// 初始化事件
		touchStartEvent.event.x = 0;
		touchStartEvent.event.y = 0;
		touchStartEvent.event.worldX = 0;
		touchStartEvent.event.worldY = 0;
		touchStartEvent.event.isIn = false;
		// 注册事件
		touchStartEvent.funcs[id] = func;
		this->_nodeTouchIDMap[id] = nodeUuid;
		return id;
	}
	uint64_t Input::onNodeTouchMove(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component *target, bool isIntercept)
	{
		if (node == nullptr)
		{
			return 0;
		}
		uint64_t id = ++this->_inputId;
		const std::string &nodeUuid = node->getUuid();
		auto [it, inserted] = this->_nodeTouchMap.try_emplace(nodeUuid);
		if (inserted)
		{
			it->second.targetUUID = nodeUuid;
			it->second.node = node;
		}
		FNodeTouchStruct &inputMoveStruct = it->second;
		FNodeTouchEventStruct &touchMoveEvent = inputMoveStruct.touchMoveEvent;
		touchMoveEvent.isIntercept = isIntercept;

		// 初始化事件
		touchMoveEvent.event.x = 0;
		touchMoveEvent.event.y = 0;
		touchMoveEvent.event.worldX = 0;
		touchMoveEvent.event.worldY = 0;
		touchMoveEvent.event.isIn = false;
		// 注册事件
		touchMoveEvent.funcs[id] = func;
		this->_nodeTouchIDMap[id] = nodeUuid;
		return id;
	}
	uint64_t Input::onNodeTouchEnd(Node2D *node, std::function<void(FNodeTouchEvent &)> func, Component *target, bool isIntercept)
	{
		if (node == nullptr)
		{
			return 0;
		}
		uint64_t id = ++this->_inputId;
		const std::string &nodeUuid = node->getUuid();
		auto [it, inserted] = this->_nodeTouchMap.try_emplace(nodeUuid);
		if (inserted)
		{
			it->second.targetUUID = nodeUuid;
			it->second.node = node;
		}
		FNodeTouchStruct &inputEndStruct = it->second;
		FNodeTouchEventStruct &touchEndEvent = inputEndStruct.touchEndEvent;
		touchEndEvent.isIntercept = isIntercept;

		// 初始化事件
		touchEndEvent.event.x = 0;
		touchEndEvent.event.y = 0;
		touchEndEvent.event.worldX = 0;
		touchEndEvent.event.worldY = 0;
		touchEndEvent.event.isIn = false;
		// 注册事件
		touchEndEvent.funcs[id] = func;
		this->_nodeTouchIDMap[id] = nodeUuid;
		return id;
	}
	void Input::offNodeTouch(Node2D *node, uint64_t id)
	{
		if (node == nullptr)
		{
			return;
		}
		const std::string &nodeUuid = node->getUuid();
		auto it = this->_nodeTouchMap.find(nodeUuid);
		if (it == this->_nodeTouchMap.end())
		{
			// 当前节点未绑定移动事件,跳过
			return;
		}
		FNodeTouchStruct &inputStruct = it->second;
		inputStruct.touchEndEvent.funcs.erase(id);
		inputStruct.touchMoveEvent.funcs.erase(id);
		inputStruct.touchStartEvent.funcs.erase(id);
		this->_nodeTouchIDMap.erase(id);
	}
	void Input::offAllNodeTouch(Node2D *node)
	{
		if (node == nullptr)
		{
			return;
		}
		const std::string &nodeUuid = node->getUuid();
		auto it = this->_nodeTouchMap.find(nodeUuid);
		if (it == this->_nodeTouchMap.end())
		{
			// 当前节点未绑定移动事件,跳过
			return;
		}
		FNodeTouchStruct &inputStruct = it->second;
		for (auto &func : inputStruct.touchEndEvent.funcs)
		{
			this->_nodeTouchIDMap.erase(func.first);
		}
		for (auto &func : inputStruct.touchMoveEvent.funcs)
		{
			this->_nodeTouchIDMap.erase(func.first);
		}
		for (auto &func : inputStruct.touchStartEvent.funcs)
		{
			this->_nodeTouchIDMap.erase(func.first);
		}

		inputStruct.touchEndEvent.funcs.clear();
		inputStruct.touchMoveEvent.funcs.clear();
		inputStruct.touchStartEvent.funcs.clear();
	}
	void Input::clear()
	{
		for (const auto &[uuid, state] : Boo::ObjectDatas::_nodes)
		{
			if (state == 0)
			{
				auto it = this->_nodeTouchMap.find(uuid);
				if (it == this->_nodeTouchMap.end())
				{
					// 当前节点未绑定移动事件,跳过
					continue;
				}
				FNodeTouchStruct &inputStruct = it->second;
				for (auto &func : inputStruct.touchEndEvent.funcs)
				{
					this->_nodeTouchIDMap.erase(func.first);
				}
				for (auto &func : inputStruct.touchMoveEvent.funcs)
				{
					this->_nodeTouchIDMap.erase(func.first);
				}
				for (auto &func : inputStruct.touchStartEvent.funcs)
				{
					this->_nodeTouchIDMap.erase(func.first);
				}

				inputStruct.touchEndEvent.funcs.clear();
				inputStruct.touchMoveEvent.funcs.clear();
				inputStruct.touchStartEvent.funcs.clear();
				this->_nodeTouchMap.erase(uuid);
			}
		}
	}
	void Input::destroy()
	{
		this->_mouseScrollMap.clear();
		this->_touchpadScrollMap.clear();
		this->_mouseButtonMap.clear();
		this->_nodeTouchMap.clear();
		this->_nodeTouchIDMap.clear();
	}

	Input::~Input()
	{
	}
} // namespace Boo