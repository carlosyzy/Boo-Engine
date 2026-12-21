# Components 输入示例

片段在引擎启动后执行，`root` 为已打开场景的根节点。

## 按钮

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

## 滑动条

```cpp
#include "core/components/ui/ui-slider.h"

void createSlider(Boo::Node2D* root) {
    auto* node = new Boo::Node2D("Slider");
    node->setSize(20, 300);
    root->addChild(node);
    auto* slider = dynamic_cast<Boo::UISlider*>(node->addComponent("UISlider"));
    if (!slider) return;
    slider->setOnProgressChanged([](float progress) { (void)progress; });
    slider->setProgress(0.5f);
}
```

## 弹窗遮罩

```cpp
#include "core/components/ui/ui-input-event-intercept.h"
// mask->addComponent("UIInputEventIntercept");
```

## 列表

```cpp
#include "core/components/ui/ui-list-view/ui-list-view.h"
#include "core/components/ui/ui-list-view/ui-list-view-item.h"

void addList(Boo::Node2D* root) {
    auto* node = new Boo::Node2D("List");
    node->setSize(300, 400);
    root->addChild(node);
    auto* list = dynamic_cast<Boo::UIListView*>(node->addComponent("UIListView"));
    if (!list) return;
    list->onActivateItemCallback([](Boo::UIListViewItem* item, int index) {
        // 根据当前 index 更新 item->getNode() 中的图片/文字。
    });
    list->onDeactivateItemCallback([](Boo::UIListViewItem* item, int index) {
        // 清理本次数据绑定产生的状态。
    });
    list->onCreateItemCallback([]() {
        auto* item = new Boo::Node2D("item");
        item->setSize(280, 48);
        return item;
    });
    list->initListView(100, 0);
}
```
