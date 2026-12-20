# Renderer API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

[MeshRenderer](mesh-renderer.md)

## camera.h

[engine/core/renderer/camera.h](../../../../engine/core/renderer/camera.h)

```cpp
Camera(std::string name, Node *node, std::string uuid = "");
void setPriority(int priority);
int getPriority();
void setGroupIDs(int groupIDs);
void addGroupID(int groupID);
void addGroupID(ENodeGroup groupID);
int getGroupIDs();
void setProjection(ECameraProjection projection);
~Camera() override;
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
BooGfx::GfxRendererCamera *getRendererCamera();
void resize(const int width, const int height);
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void RenderBefore();
void RenderPresent(BooGfx::GfxRendererCamera *target);
void OnDisable() override;
void OnDestroy() override;
```
