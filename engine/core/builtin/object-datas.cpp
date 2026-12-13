#include "object-datas.h"
#include "core/component/component.h"
#include "core/scene/node.h"
namespace Boo {
    std::unordered_map<std::string, int> ObjectDatas::_components={};
    std::unordered_map<std::string, int> ObjectDatas::_nodes={};

    void ObjectDatas::init() {
        ObjectDatas::_nodes.reserve(500);
        ObjectDatas::_components.reserve(500);
    }
    void ObjectDatas::addNode(Node* node) {
        ObjectDatas::_nodes[node->getUuid()] = 1;
    }
    void ObjectDatas::removeNode(Node* node) {
        ObjectDatas::_nodes[node->getUuid()] = 0;
    }
    void ObjectDatas::addComponent(Component* component) {
        ObjectDatas::_components[component->getUuid()] = 1;
    }
    void ObjectDatas::removeComponent(Component* component) {
        ObjectDatas::_components[component->getUuid()] = 0;
    }
}
