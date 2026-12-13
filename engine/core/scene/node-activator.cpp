#include "node-activator.h"
#include "node.h"
#include "core/component/component.h"
#include "core/component/component-activator.h"
namespace Boo
{
    void NodeActivator::activateNode(Node *node, bool active)
    {
        if (active)
        {
            std::vector<Component *> _awakeComps;
            std::vector<Component *> _enableComps;
            NodeActivator::_activateNodeRecursively(node, _awakeComps, _enableComps);
            for (size_t i = 0; i < _awakeComps.size(); i++)
            {
                NodeActivator::awakeComponent(_awakeComps[i]);
            }
            for (size_t i = 0; i < _enableComps.size(); i++)
            {
                NodeActivator::enableComponent(_enableComps[i]);
            }
        }
        else
        {
            NodeActivator::_deactivateNodeRecursively(node);
        }
    }
    void NodeActivator::destroyNode(Node *node)
    {
        std::vector<Node *> destroyNodes;
        std::vector<Component *> destroyComps;
        NodeActivator::_destroyNodeRecursively(node, destroyNodes, destroyComps);
        //  倒序排列
        std::reverse(destroyNodes.begin(), destroyNodes.end());
        std::reverse(destroyComps.begin(), destroyComps.end());
        for (size_t i = 0; i < destroyComps.size(); i++)
        {
            ComponentActivator::destroyComponent(destroyComps[i]);
        }
        for (size_t i = 0; i < destroyNodes.size(); i++)
        {
           destroyNodes[i]->_destroyAfter();
        }
    }

    void NodeActivator::_activateNodeRecursively(Node *node, std::vector<Component *> &awakeComps, std::vector<Component *> &enableComps)
    {
        node->_setActiveInHierarchy(true);
        std::vector<Component *> &components = node->getComponents();
        for (Component *component : components)
        {
            awakeComps.push_back(component);
            enableComps.push_back(component);
        }
        std::vector<Node *> &nodes = node->getChildren();
        for (Node *child : nodes)
        {
            if (child->getActive())
            {
                NodeActivator::_activateNodeRecursively(child, awakeComps, enableComps);
            }
        }
    }
    void NodeActivator::_deactivateNodeRecursively(Node *node)
    {
        node->_setActiveInHierarchy(false);
        std::vector<Component *> components = node->getComponents();
        for (Component *component : components)
        {
            NodeActivator::disableComponent(component);
        }
        std::vector<Node *> nodes = node->getChildren();
        for (Node *child : nodes)
        {
            if (child->getActive())
            {
                NodeActivator::_deactivateNodeRecursively(child);
            }
        }
    }
    void NodeActivator::_destroyNodeRecursively(Node *node, std::vector<Node *> &destroyNodes, std::vector<Component *> &destroyComps)
    {
        destroyNodes.push_back(node);
        std::vector<Component *> components = node->getComponents();
        for (Component* component : components)
        {
            destroyComps.push_back(component);
        }
        std::vector<Node *> nodes = node->getChildren();
        for (Node *child : nodes)
        {
            NodeActivator::_destroyNodeRecursively(child, destroyNodes, destroyComps);
        }
    }
    void NodeActivator::awakeComponent(Component *component)
    {
        ComponentActivator::awakeComponent(component);
    }
    void NodeActivator::enableComponent(Component *component)
    {
        ComponentActivator::enableComponent(component);
    }
    void NodeActivator::disableComponent(Component *component)
    {
        ComponentActivator::disableComponent(component);
    }
}
