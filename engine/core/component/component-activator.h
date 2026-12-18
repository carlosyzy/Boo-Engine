#pragma once
namespace Boo
{
    class Component;
    class ComponentActivator
    {
    public:
        void static awakeComponent(Component *component);
        void static enableComponent(Component *component);
        void static disableComponent(Component *component);
        void static destroyComponent(Component *component);
    };
}
