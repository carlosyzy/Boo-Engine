#include "object-destory.h"
#include "core/component/component.h"
#include "core/scene/node.h"
#include "core/scene/scene.h"
namespace Boo
{
    ObjectDestory::ObjectDestory()
    {
    }
    ObjectDestory::~ObjectDestory()
    {
    }
    void ObjectDestory::addComponent(Component *comp)
    {
        this->_compClearCaches.push_back(comp);
    }
    void ObjectDestory::addNode(Node *node)
    {
        this->_nodeClearCaches.push_back(node);
    }
    void ObjectDestory::update(float deltaTime)
    {
        // 清除组件缓存
        for (auto comp : this->_compClearCaches)
        {
            if (comp != nullptr)
            {
                delete comp;
            }
            comp = nullptr;
        }
        this->_compClearCaches.clear();
        for (auto node : this->_nodeClearCaches)
        {
            if (node != nullptr)
            {
                delete node;
            }
            node = nullptr;
        }
        this->_nodeClearCaches.clear();
    }

}
