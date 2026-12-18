# Scene API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。Scene 与各类 Node 均不可继承，见 [踩坑记录](pitfalls.md)。

## scene.h

[engine/core/scene/scene.h](../../../../engine/core/scene/scene.h)

```cpp
Scene(const std::string name, const std::string uuid = "");
void createRoot2D();
void createRoot3D();
Node3D *getRoot3D();
Node2D *getRoot2D();
void setPosition(float x, float y, float z) override;
void setWorldPosition(float x, float y, float z) override;
void setScale(float x, float y, float z) override;
void setWorldScale(float x, float y, float z) override;
void setEulerAngles(float x, float y, float z) override;
void setRotation(float x, float y, float z, float w) override;
void setWorldRotation(float x, float y, float z, float w) override;
void setActive(bool active) override;
Component *addComponent(std::string name, std::string uuid = "") override;
void destroy() override;
~Scene();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void _collectFrameComponents(Node *node);
void _collectFrameNodes(Node *node);
void launch();
virtual void update(float &dt);
virtual void lateUpdate(float &dt);
void clearNodeFrameFlag() override;
```
