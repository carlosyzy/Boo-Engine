# ui-slider.h

[engine/core/components/ui/ui-slider.h](../../../../engine/core/components/ui/ui-slider.h)

```cpp
UISlider(std::string name, Node *node, std::string uuid = "");
~UISlider() override;
void setDirection(EUISliderDirection direction);
void setBarNode(std::string childName);
void setOnProgressChanged(std::function<void(float progress)> callback);
float getProgress();
void setProgress(float progress);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void OnDisable() override;
void OnDestroy() override;
```
