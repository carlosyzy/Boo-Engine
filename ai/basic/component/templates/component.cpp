// <component_name>.cpp
#include "<component_name>.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"

<ComponentName>::<ComponentName>(std::string name, Boo::Node* node, std::string uuid)
    : Boo::Component(name, node, uuid) {
    // 2D 专用组件使用 Layer2D，3D 专用组件改为 Layer3D。
    _layer = Boo::EComponentLayer::Layer2D;
}

<ComponentName>::~<ComponentName>() {}

void <ComponentName>::OnAwake() {
    LOGI("<ComponentName>::OnAwake");
}

void <ComponentName>::OnEnable() {}

void <ComponentName>::Update(float deltaTime) {}

void <ComponentName>::LateUpdate(float deltaTime) {}

void <ComponentName>::OnDisable() {}

void <ComponentName>::OnDestroy() {
    LOGI("<ComponentName>::OnDestroy");
}
