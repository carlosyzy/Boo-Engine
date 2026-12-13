#include "component.h"
#include "boo.h"
#include "log.h"
#include "core/util/uuid-util.h"
#include "core/scene/node.h"
#include "core/component/component-activator.h"
#include "core/builtin/object-datas.h"

namespace Boo
{

    Component::Component(std::string name, Node *node, std::string uuid) : _uuid(uuid),
                                                                           _name(name),
                                                                           _layer(EComponentLayer::Default),
                                                                           _node(node),
                                                                           _isEnabled(true)
    {
        if (this->_uuid.size() <= 0)
        {
            this->_uuid = UuidUtil::generateUUID();
        }
        // 组件默认启用
        this->_isEnabled = true;
        this->_isValid = true;
        ObjectDatas::addComponent(this);
    }
    void Component::_awakeBefore()
    {
        this->OnAwake();
    }
    void Component::_enableBefore()
    {
        this->OnEnable();
    }
    void Component::_disableBefore()
    {
        this->OnDisable();
    }
    void Component::_destroyBefore()
    {
        ObjectDatas::removeComponent(this);
        this->OnDestroy();
        this->_isValid = false;
    }
    void Component::_privateDestroy()
    {
        this->setEnabled(false);
        ComponentActivator::destroyComponent(this);
        game->addCompClearCaches(this);
    }
    const std::string Component::getUuid()
    {
        return this->_uuid;
    }
    const std::string Component::getName()
    {
        return this->_name;
    }
    Node *Component::getNode()
    {
        return this->_node;
    }
    EComponentLayer Component::getLayer()
    {
        return this->_layer;
    }
    bool Component::getValid()
    {
        return this->_isValid;
    }

    bool Component::getEnabled()
    {
        return this->_isEnabled;
    }
    bool Component::getEnabledInHierarchy()
    {
        return this->_isEnabled && this->_node && this->_node->getActiveInHierarchy();
    }

    void Component::setEnabled(bool enabled)
    {
        if (this->_node == nullptr)
        {
            return;
        }
        if (this->_isEnabled == enabled)
        {
            return;
        }
        this->_isEnabled = enabled;
        if (!this->_node->getActiveInHierarchy())
        {
            return;
        }
        if (enabled)
        {
            ComponentActivator::awakeComponent(this);
            ComponentActivator::enableComponent(this);
        }
        else
        {
            ComponentActivator::disableComponent(this);
        }
    }
    /**
     * @brief 组件唤醒函数
     * 组件被添加到节点后,第一次激活会调用Awake函数
     */
    void Component::OnAwake()
    {
    }
    /**
     * @brief 组件启用函数
     * 组件被激活后,会调用Enable函数
     */
    void Component::OnEnable()
    {
    }

    void Component::Update(float deltaTime)
    {
    }
    void Component::LateUpdate(float deltaTime)
    {
    }
    /**
     * @brief 组件禁用函数
     * 组件被禁用后,会调用Disable函数
     */
    void Component::OnDisable()
    {
    }
    void Component::destroy()
    {
        this->_node->removeComponent(this);
    }
    void Component::OnDestroy() {
       
    }

    Component::~Component()
    {
        this->_node = nullptr;
    }

} // namespace Boo
