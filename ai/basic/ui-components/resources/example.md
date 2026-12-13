# 公共UI组件示例

在已打开场景的root下创建按钮。

```cpp
#include "boo.h"
#include "core/scene/node-2d.h"
#include "core/components/ui/ui-button.h"
#include "core/renderer/ui/ui-sprite.h"

void createButton(Boo::Node2D* root) {
    auto* node = new Boo::Node2D("Button");
    node->setSize(120, 50);
    root->addChild(node);
    auto* sprite = dynamic_cast<Boo::UISprite*>(node->addComponent("UISprite"));
    sprite->setMaterial(Boo::AssetBuiltinMaterial::UI);
    sprite->setSizeMode(Boo::ESizeMode::Custom);
    sprite->setTexture(Boo::AssetBuiltinTexture::Default);
    auto* button = dynamic_cast<Boo::UIButton*>(node->addComponent("UIButton"));
    button->setType(Boo::EUIButtonType::Scale);
    button->setOnClickListener([](Boo::FNodeTouchEvent& event) { (void)event; });
}

```
