// <component_name>.h
#ifndef <COMPONENT_NAME>_H
#define <COMPONENT_NAME>_H

#include "core/component/component.h"
#include "core/component/component-register.h"

namespace Boo {
    class Node;
}

class <ComponentName> : public Boo::Component {
public:
    <ComponentName>(std::string name, Boo::Node* node, std::string uuid = "");
    ~<ComponentName>() override;

    void OnAwake() override;
    void OnEnable() override;
    void Update(float deltaTime) override;
    void LateUpdate(float deltaTime) override;
    void OnDisable() override;
    void OnDestroy() override;
};

REGISTER_COMPONENT(<ComponentName>, "组件描述")

#endif // <COMPONENT_NAME>_H
