#pragma once
#include <vector>
#include <string>
#include <unordered_map>

namespace Boo
{
    class Component;
    class Node;
    class ObjectDatas
    {
    public:
        static std::unordered_map<std::string, int> _components;
        static std::unordered_map<std::string, int> _nodes;
    public:
        static void init();
        static void addNode(Node *node);
        static void removeNode(Node *node);
        static void addComponent(Component *component);
        static void removeComponent(Component *component);
    };

}
