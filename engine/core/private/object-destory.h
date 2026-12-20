#pragma once
#include <vector>

namespace Boo
{
    class Component;
    class Node;
    class Scene;
    class ObjectDestory
    {
    private:
        // 组件清理相关
        std::vector<Component *> _compClearCaches;
        // 节点清理相关
        std::vector<Node *> _nodeClearCaches;
    public:
        ObjectDestory();
        ~ObjectDestory();
        void addComponent(Component *comp);
        void addNode(Node *node);
        void update(float deltaTime);
    };
}
