#include "component-activator.h"
#include "component.h"
#include "component-type.h"
namespace Boo
{
    void ComponentActivator::awakeComponent(Component *component)
    {
        if (component == nullptr)
        {
            return;
        }
        if ((component->_flag & int(EComponentFlag::Awaked)) == 0)
        {
            component->_flag |= int(EComponentFlag::Awaked);
            component->_awakeBefore();
        }
    }
    void ComponentActivator::enableComponent(Component *component)
    {
        if (component == nullptr)
        {
            return;
        }
        if (!component->getEnabled())
        {
            return;
        }
        if ((component->_flag & int(EComponentFlag::Enabled)) == 0)
        {
            component->_flag |= int(EComponentFlag::Enabled);
            component->_enableBefore();
        }
    }
    void ComponentActivator::disableComponent(Component *component)
    {
        if (component == nullptr)
        {
            return;
        }
        if ((component->_flag & int(EComponentFlag::Enabled)) != 0)
        {
            component->_flag &= ~int(EComponentFlag::Enabled);
            component->_flag |= int(EComponentFlag::Disabled);
            component->_disableBefore();
        }
    }
    void ComponentActivator::destroyComponent(Component *component)
    {
        if (component == nullptr)
        {
            return;
        }
        if ((component->_flag & int(EComponentFlag::Awaked)) != 0)
        {
            component->_flag |= int(EComponentFlag::Destroyed);
            component->_destroyBefore();
        }
    }
} // namespace Boo
