#include "scene.h"
#include <iostream>
#include <utility>
#include "boo.h"
#include "log.h"
#include "core/util/uuid-util.h"
#include "core/gfx/gfx-manager.h"

namespace Boo
{

	Scene::Scene(const std::string name, const std::string uuid)
	{
		this->_groupID = 0;
		this->_layer = ENodeLayer::Scene;
		this->_name = name;
		this->_uuid = uuid.empty() ? UuidUtil::generateUUID() : uuid;
		this->_active = true;
		this->_isActiveInHierarchy = true;
		this->_position.set(0.0f, 0.0f, 0.0f);
		this->_scale.set(1.0f, 1.0f, 1.0f);
		this->_eulerAngles.set(0.0f, 0.0f, 0.0f);
		this->_rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
		this->_worldPosition.set(0.0f, 0.0f, 0.0f);
		this->_worldScale.set(1.0f, 1.0f, 1.0f);
		this->_worldRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
		this->_localMatrix = Mat4::identity();
		this->_worldMatrix = Mat4::identity();
		this->_worldTransformFlag = static_cast<uint32_t>(ENodeTransformFlag::ALL_FLAG);
		this->_frameTransformFlag = static_cast<uint32_t>(ENodeTransformFlag::ALL_FLAG);
		this->_root2D = nullptr;
		this->_root3D = nullptr;
		this->_parent = nullptr;
		this->_init();
		this->createRoot2D();
		this->createRoot3D();
		// BooGfx::GfxManager::getInstance()->setMainLitDir(0.0, -1, -1.0, 0.0f);
		// BooGfx::GfxManager::getInstance()->setMainLitColor(1.0f, 1.0f, 1.0f, 1.0f);
	}
	void Scene::createRoot2D()
	{
		if (this->_root2D != nullptr)
		{
			return;
		}
		this->_root2D = new Node2D("root2D");
		this->_root2D->setGroupId(uint32_t(ENodeGroup::Node2D));
		// 跟节点上锁
		this->addChild(this->_root2D);
		this->_root2D->setSize(screen->getDesignWidth(), screen->getDesignHeight());
	}
	void Scene::createRoot3D()
	{
		if (this->_root3D != nullptr)
		{
			return;
		}
		this->_root3D = new Node3D("root3D");
		this->_root3D->setGroupId(uint32_t(ENodeGroup::Node3D));
		this->addChild(this->_root3D);
		// 跟节点上锁
	}
	Node3D *Scene::getRoot3D()
	{
		if (this->_root3D == nullptr)
		{
			LOGW("[Boo:Scene]::3D root node is null");
			return nullptr;
		}
		return this->_root3D;
	}
	Node2D *Scene::getRoot2D()
	{
		if (this->_root2D == nullptr)
		{
			LOGW("[Boo:Scene]::2D root node is null");
			return nullptr;
		}
		return this->_root2D;
	}
	void Scene::launch()
	{
		LOGI("[Boo:Scene]::Launching scene '%s'", this->getName().c_str());
		NodeActivator::activateNode(this, true);
	}

	void Scene::setPosition(float x, float y, float z)
	{
		LOGW("[Boo:Scene]::Scene does not support setting position");
	}
	void Scene::setWorldPosition(float x, float y, float z)
	{
		LOGW("[Boo:Scene]::Scene does not support setting world position");
	}
	void Scene::setScale(float x, float y, float z)
	{
		LOGW("[Boo:Scene]::Scene does not support setting scale");
	}
	void Scene::setWorldScale(float x, float y, float z)
	{
		LOGW("[Boo:Scene]::Scene does not support setting world scale");
	}
	void Scene::setEulerAngles(float x, float y, float z)
	{
		LOGW("[Boo:Scene]::Scene does not support setting Euler angles");
	}
	void Scene::setRotation(float x, float y, float z, float w)
	{
		LOGW("[Boo:Scene]::Scene does not support setting rotation");
	}
	void Scene::setWorldRotation(float x, float y, float z, float w)
	{
		LOGW("[Boo:Scene]::Scene does not support setting world rotation");
	}
	void Scene::_updateWorldTransform()
	{
	}
	void Scene::setActive(bool active)
	{
		this->_active = true;
		LOGW("[Boo:Scene]::Scene does not support setting active state");
	}
	Component *Scene::addComponent(std::string name, std::string uuid)
	{
		LOGW("[Boo:Scene]::Scene does not support adding components");
		return nullptr;
	}

	void Scene::update(float &dt)
	{
		this->_frameComponents.clear();
		this->_collectFrameComponents(this->_root3D);
		this->_collectFrameComponents(this->_root2D);
		for (Component *component : this->_frameComponents)
		{
			if (component->getEnabledInHierarchy())
			{
				component->Update(dt);
			}
		}
		this->_frameComponents.clear();
	}
	void Scene::lateUpdate(float &dt)
	{
		this->_frameComponents.clear();
		this->_collectFrameComponents(this->_root3D);
		this->_collectFrameComponents(this->_root2D);
		for (Component *component : this->_frameComponents)
		{
			if (component->getEnabledInHierarchy())
			{
				component->LateUpdate(dt);
			}
		}
		this->_frameComponents.clear();
	}
	void Scene::_collectFrameComponents(Node *node)
	{
		if (node == nullptr)
		{
			return;
		}
		std::vector<Component *> &components = node->getComponents();
		this->_frameComponents.insert(this->_frameComponents.end(), components.begin(), components.end());

		for (auto child : node->getChildren())
		{
			this->_collectFrameComponents(child);
		}
	}
	void Scene::clearNodeFrameFlag()
	{
		Node::clearNodeFrameFlag();
	}
	void Scene::destroy()
	{
		this->_root2D->destroy();
		this->_root3D->destroy();
		NodeActivator::destroyNode(this);
	}
	Scene::~Scene()
	{
		this->_root2D = nullptr;
		this->_root3D = nullptr;
	}

} // namespace Boo
