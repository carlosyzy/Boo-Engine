# ui-mask.h

[engine/core/renderer/ui/ui-mask.h](../../../../engine/core/renderer/ui/ui-mask.h)

```cpp
UIMask(std::string name, Node *node, std::string uuid = "");
~UIMask() override;
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void lateRender(Camera *camera);
void OnDisable() override;
void OnDestroy() override;
```
