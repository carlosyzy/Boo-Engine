#pragma once
#include <vector>
namespace Boo
{
    class Node;
    class Component;

    class NodeActivator
    {
    public:
        void static activateNode(Node *node, bool active);
        void static destroyNode(Node *node);
        /**
         * 递归激活节点及其子节点
         */
        void static _activateNodeRecursively(Node *node,std::vector<Component *> &awakeComps,std::vector<Component *> &enableComps);
        /**
         * 递归禁用节点及其子节点
         */
        void static _deactivateNodeRecursively(Node *node);

        void static _destroyNodeRecursively(Node *node,std::vector<Node *> &destroyNodes,std::vector<Component *> &destroyComps);


        void static awakeComponent(Component *component);
        void static enableComponent(Component *component);
        void static disableComponent(Component *component);
    };
}
