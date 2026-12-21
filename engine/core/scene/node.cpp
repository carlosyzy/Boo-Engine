#include "node.h"
#include "log.h"
#include "boo.h"
#include "core/component/component.h"
#include "core/private/object-datas.h"

namespace Boo
{
	void Node::_init()
	{
		ObjectDatas::addNode(this);
		this->_isValid = true;
	}
	ENodeLayer Node::getLayer() const
	{
		return this->_layer;
	}

	const std::string &Node::getUuid() const
	{
		return this->_uuid;
	}
	void Node::setUuid(const std::string &uuid)
	{
		this->_uuid = uuid;
	}
	void Node::setName(const std::string &name)
	{
		this->_name = name;
	}
	const std::string &Node::getName() const
	{
		return this->_name;
	}
	int Node::getGroupId() const
	{
		return this->_groupID;
	}
	void Node::setGroupId(int groupID)
	{
		this->_groupID = groupID;
	}
	bool Node::getValid() const
	{
		return this->_isValid;
	}

	void Node::setPosition(float x, float y, float z)
	{
		if (this->_privateIsLocked)
			return;
		if (this->_position.getX() == x && this->_position.getY() == y && this->_position.getZ() == z)
		{
			return;
		}
		this->_position.set(x, y, z);
		this->_updateWorldTransformFlag(ENodeTransformFlag::POSITION_FLAG);
	}
	/**
	 * 获取本地位置
	 */
	Vec3 Node::getPosition() const
	{
		return this->_position;
	}
	/**
	 * 设置世界位置
	 */
	void Node::setWorldPosition(float x, float y, float z)
	{
		if (this->_parent == nullptr)
			return;
		if (this->_privateIsLocked)
			return;
		if (this->_worldPosition.getX() == x && this->_worldPosition.getY() == y && this->_worldPosition.getZ() == z)
		{
			return;
		}
		Mat4 parentMatInv{};
		Vec3 worldPos(x, y, z);
		Mat4::inverse(this->_parent->getWorldMatrix(), parentMatInv);
		Vec3 localPos{};
		Mat4::multiplyVec3(parentMatInv, worldPos, localPos);
		this->setPosition(localPos.getX(), localPos.getY(), localPos.getZ());
	}
	/**
	 * 获取世界位置
	 */
	Vec3 Node::getWorldPosition()
	{
		this->_updateWorldTransform();
		return this->_worldPosition;
	}
	/**
	 * 设置欧拉角
	 */
	void Node::setEulerAngles(float x, float y, float z)
	{
		if (this->_privateIsLocked)
			return;
		if (this->_eulerAngles.getX() == x && this->_eulerAngles.getY() == y && this->_eulerAngles.getZ() == z)
		{
			return;
		}
		Quat rotation;
		Quat::fromEuler(x, y, z, rotation);
		this->setRotation(rotation.getX(), rotation.getY(), rotation.getZ(), rotation.getW());
	}
	/**
	 * 获取欧拉角
	 */
	Vec3 Node::getEulerAngles() const
	{
		return this->_eulerAngles;
	}
	/**
	 * 设置四元素角度
	 */
	void Node::setRotation(float x, float y, float z, float w)
	{
		if (this->_privateIsLocked)
			return;
		if (this->_rotation.getX() == x && this->_rotation.getY() == y && this->_rotation.getZ() == z && this->_rotation.getW() == w)
		{
			return;
		}
		this->_rotation.set(x, y, z, w);
		Quat::toEuler(this->_rotation, this->_eulerAngles);
		this->_updateWorldTransformFlag(ENodeTransformFlag::ROTATION_FLAG);
	}
	/**
	 * 获取本地角度
	 */
	Quat Node::getRotation() const
	{
		return this->_rotation;
	}
	/**
	 * 设置世界角度
	 */
	void Node::setWorldRotation(float x, float y, float z, float w)
	{
		if (this->_parent == nullptr)
			return;
		if (this->_privateIsLocked)
			return;
		if (this->_worldRotation.getX() == x && this->_worldRotation.getY() == y && this->_worldRotation.getZ() == z && this->_worldRotation.getW() == w)
		{
			return;
		}
		const Quat &parentWorldQuat = this->_parent->getWorldRotation();
		Quat conjugateQuat;
		Quat::conjugate(parentWorldQuat, conjugateQuat);
		Quat localQuat{0, 0, 0, 1};
		Quat worldQuat{x, y, z, w};
		Quat::multiply(conjugateQuat, worldQuat, localQuat);
		this->setRotation(localQuat.getX(), localQuat.getY(), localQuat.getZ(), localQuat.getW());
	}
	Quat Node::getWorldRotation()
	{
		this->_updateWorldTransform();
		return this->_worldRotation;
	}

	/**
	 * 设置本地缩放
	 */
	void Node::setScale(float x, float y, float z)
	{
		if (this->_privateIsLocked)
			return;
		if (this->_scale.getX() == x && this->_scale.getY() == y && this->_scale.getZ() == z)
		{
			return;
		}
		this->_scale.set(x, y, z);
		this->_updateWorldTransformFlag(ENodeTransformFlag::SCALE_FLAG);
	}
	/**
	 * 获取本地缩放
	 */
	Vec3 Node::getScale() const
	{
		return this->_scale;
	}
	/**
	 * 设置世界缩放
	 */
	void Node::setWorldScale(float x, float y, float z)
	{
		if (this->_parent == nullptr)
			return;
		if (this->_privateIsLocked)
			return;
		if (this->_worldScale.getX() == x && this->_worldScale.getY() == y && this->_worldScale.getZ() == z)
		{
			return;
		}
		Mat4 parentMatInv{};
		Mat4::inverse(this->_parent->getWorldMatrix(), parentMatInv);
		// 1. 构建一个"只有缩放"的世界矩阵
		Mat4 _worldScaleMatrix{};
		_worldScaleMatrix.setM0(x);
		_worldScaleMatrix.setM5(y);
		_worldScaleMatrix.setM10(z);
		// 2. 用世界矩阵的逆矩阵乘以"只有缩放"的世界矩阵,得到"只有缩放"的本地矩阵
		Mat4 localMatrix{};
		Mat4::multiply(parentMatInv, _worldScaleMatrix, localMatrix);
		// 3. 从本地矩阵中提取缩放
		Vec3 localScale{};
		Mat4::getScale(localMatrix, localScale);
		this->setScale(localScale.getX(), localScale.getY(), localScale.getZ());
	}
	/**
	 * @brief 设置本地矩阵
	 * @param matrix 本地矩阵
	 */
	void Node::setMatrix(const Mat4 &matrix)
	{
		Mat4::toSRT(matrix, &this->_position, &this->_rotation, &this->_scale);
		Quat::toEuler(this->_rotation, this->_eulerAngles);
		this->_updateWorldTransformFlag(ENodeTransformFlag::ALL_FLAG);
	}

	const Mat4 &Node::getLocalMatrix() const
	{
		return this->_localMatrix;
	}
	/**
	 * 获取世界缩放
	 */
	Vec3 Node::getWorldScale()
	{
		this->_updateWorldTransform();
		return this->_worldScale;
	}
	void Node::_updateWorldTransformFlag(ENodeTransformFlag flag)
	{
		this->_worldTransformFlag |= static_cast<uint32_t>(flag);
		this->_frameTransformFlag |= static_cast<uint32_t>(flag);
		// 更新渲染节点的模型矩阵
		for (auto &child : this->_children)
		{
			child->_updateWorldTransformFlag(flag);
		}
	}
	void Node::_updateWorldTransform()
	{
		// 通过位移,旋转,缩放计算本地矩阵
		this->_localMatrix.fromTRS(this->_position, this->_rotation, this->_scale);
		if (this->_parent)
		{
			Mat4::multiply(this->_localMatrix, this->_parent->getWorldMatrix(), this->_worldMatrix);
		}
		else
		{
			this->_worldMatrix = this->_localMatrix;
		}
		Mat4::getPosition(this->_worldMatrix, this->_worldPosition);
		Mat4::getScale(this->_worldMatrix, this->_worldScale);
		Mat4::getRotation(this->_worldMatrix, this->_worldRotation);
		this->_worldTransformFlag = static_cast<uint32_t>(ENodeTransformFlag::NONE_FLAG);
	}
	/**
	 * @brief 当前节点在当前帧帧内是否发生了变换
	 * @return true 发生了变换
	 * @return false 没有发生变换
	 */
	bool Node::hasFrameTransformFlag()
	{
		return (this->_frameTransformFlag != static_cast<uint32_t>(ENodeTransformFlag::NONE_FLAG));
	}
	/**
	 * @brief 获取世界矩阵
	 * @return Mat4 世界矩阵
	 */
	const Mat4 &Node::getWorldMatrix()
	{
		this->_updateWorldTransform();
		return this->_worldMatrix;
	}
	std::vector<Node *> &Node::getChildren()
	{
		return this->_children;
	}
	Node *Node::getChildByName(std::string name)
	{
		for (auto &child : this->_children)
		{
			if (child->_name == name)
			{
				return child;
			}
		}
		return nullptr;
	}
	void Node::_privateDelChild(Node *node)
	{
		if (nullptr == node)
		{
			LOGW("[Boo:Node]::Cannot remove child node: node pointer is null");
			return;
		}
		// 使用标准算法更安全
		auto it = std::find(this->_children.begin(), this->_children.end(), node);
		if (it != this->_children.end())
		{
			this->_children.erase(it);
		}
	}
	void Node::_privateAddChild(Node *node)
	{
		if (nullptr == node)
		{
			LOGW("[Boo:Node]::Cannot add child node: node pointer is null");
			return;
		}
		this->_children.push_back(node);
	}
	/**
	 * @brief 获取父节点
	 * @return Node* 父节点
	 */
	Node *Node::getParent()
	{
		return this->_parent;
	}
	/**
	 * 添加子节点
	 */
	void Node::addChild(Node *child)
	{
		if (nullptr == child)
		{
			LOGW("[Boo:Node]::Cannot add child node: child pointer is null");
			return;
		}
		child->setParent(this);
	}
	/**
	 * 从父节点中移除子节点
	 */
	void Node::removeChild(Node *node)
	{
		if (nullptr == node)
		{
			LOGW("[Boo:Node]::Cannot remove child node: node pointer is null");
			return;
		}
		node->setParent(nullptr);
	}
	/**
	 * @brief 从父节点中移除
	 */
	void Node::removeFromParent()
	{
		if (this->_parent == nullptr)
		{
			return;
		}
		this->_parent->removeChild(this);
		this->_parent = nullptr;
	}

	void Node::setParent(Node *parent)
	{
		if (this->_parent == parent)
		{
			LOGW("[Boo:Node]::'%s' is already child of parent '%s'", this->getName().c_str(), this->_parent->getName().c_str());
			return;
		}
		Node *oldParent = this->_parent;
		// 从旧父节点中移除子节点
		if (oldParent)
		{
			oldParent->_privateDelChild(this);
		}
		this->_parent = parent;
		if (parent)
		{
			parent->_privateAddChild(this);
		}
		bool shouldActiveInHierarchy = this->_active && this->_parent && this->_parent->getActiveInHierarchy();
		NodeActivator::activateNode(this, shouldActiveInHierarchy);
	}

	void Node::setActive(bool active)
	{
		if (this->_active == active)
		{
			return;
		}
		this->_active = active;
		if (this->_parent == nullptr)
		{
			return;
		}
		bool shouldActiveInHierarchy = this->_active && this->_parent && this->_parent->getActiveInHierarchy();
		NodeActivator::activateNode(this, shouldActiveInHierarchy);
	}

	bool Node::getActive() const
	{
		return this->_active;
	}
	/**
	 * @brief 获取节点是否激活在整个世界节点结构中
	 * @return true 激活
	 * @return false 未激活
	 */
	const bool Node::getActiveInHierarchy() const
	{
		return this->_isActiveInHierarchy;
	}
	void Node::_setActiveInHierarchy(bool active)
	{
		this->_isActiveInHierarchy = active;
	}

	void Node::destroyAllChildren()
	{
		// 销毁
		for (size_t i = 0; i < this->_children.size(); i++)
		{
			this->_children[i]->destroy();
		}
	}
	void Node::destroy()
	{
		this->setParent(nullptr);
		NodeActivator::destroyNode(this);
	}
	void Node::_destroyAfter()
	{
		ObjectDatas::removeNode(this);
		this->_isValid = false;
		game->addNodeClearCaches(this);
		this->_children.clear();
		this->_components.clear();
	}

	/**
	 * 添加组件
	 */
	Component *Node::addComponent(std::string name, std::string uuid)
	{
		return nullptr;
	}
	/*
	 * 获取组件
	 */
	Component *Node::getComponent(const std::string &name)
	{
		for (auto component : this->_components)
		{
			if (component != nullptr && component->getName() == name)
			{
				return component;
			}
		}
		return nullptr;
	}
	/**
	 * 获取所有组件
	 */
	std::vector<Component *> &Node::getComponents()
	{
		return this->_components;
	}
	/**
	 * 移除指定组件
	 */
	void Node::removeComponent(Component *component)
	{
		if (component == nullptr)
		{
			return;
		}
		auto comp = std::find(this->_components.begin(), this->_components.end(), component);
		if (comp != this->_components.end())
		{
			this->_components.erase(comp);
			component->_privateDestroy();
		}
	}

	void Node::clearNodeFrameFlag()
	{
		this->_frameTransformFlag = static_cast<uint32_t>(ENodeTransformFlag::NONE_FLAG);
		for (auto &child : this->_children)
		{
			child->clearNodeFrameFlag();
		}
	}

} // namespace Boo


	// void Node::update(float dt)
	// {
	// 	// 更新组件
	// 	std::vector<Component *> components = this->_components;
	// 	for (auto &component : components)
	// 	{
	// 		if (!component->getEnabledInHierarchy())
	// 			continue;
	// 		component->Update(dt);
	// 	}
	// 	// 更新子节点
	// 	std::vector<Node *> children = this->_children;
	// 	for (auto &child : children)
	// 	{
	// 		child->update(dt);
	// 	}
	// }
	// void Node::lateUpdate(float dt)
	// {
	// 	// 更新组件
	// 	std::vector<Component *> components = this->_components;
	// 	for (auto &component : components)
	// 	{
	// 		if (!component->getEnabledInHierarchy())
	// 			continue;
	// 		component->LateUpdate(dt);
	// 	}
	// 	// 更新子节点
	// 	std::vector<Node *> children = this->_children;
	// 	for (auto &child : children)
	// 	{
	// 		child->lateUpdate(dt);
	// 	}
	// }
