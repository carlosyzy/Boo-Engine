# editor-camera.h

[engine/core/components/tool/editor-camera.h](../../../../engine/core/components/tool/editor-camera.h)

注册名 `EditorCamera`，挂载 Node3D；公开接口只有生命周期方法，交互参数为私有成员，当前不可配置。

```cpp
EditorCamera(std::string name, Node *node, std::string uuid);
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
