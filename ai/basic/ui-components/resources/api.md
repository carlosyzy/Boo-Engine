# UI公共组件 API

## ui-button.h

[common/engine/core/components/ui/ui-button.h](../../../../engine/core/components/ui/ui-button.h)

```cpp
UIButton(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void OnDisable() override;
void OnDestroy() override;
~UIButton() override;
void setType(EUIButtonType type);
void setNormalScale(float x, float y, float z);
void setPressedScale(float x, float y, float z);
void setNormalTexture(std::string texture);
void setPressedTexture(std::string texture);
void setOnClickListener(std::function<void(FNodeTouchEvent &event)> callback);
```

## ui-slider.h

[common/engine/core/components/ui/ui-slider.h](../../../../engine/core/components/ui/ui-slider.h)

```cpp
UISlider(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void OnDisable() override;
void OnDestroy() override;
~UISlider() override;
void setDirection(EUISliderDirection direction);
void setBarNode(std::string childName);
void setOnProgressChanged(std::function<void(float progress)> callback);
float getProgress();
void setProgress(float progress);
```

## ui-input-event-intercept.h

[engine源码](../../../../engine/core/components/ui/ui-input-event-intercept.h)

注册类名为UIInputEventIntercept，通过node->addComponent("UIInputEventIntercept")添加；无额外交互配置接口。
