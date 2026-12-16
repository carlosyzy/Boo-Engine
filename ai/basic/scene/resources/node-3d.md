# node-3d.h

[engine/core/scene/node-3d.h](../../../../engine/core/scene/node-3d.h)

```cpp
Node3D(const std::string name, const std::string uuid = "");
void setPosition(float x, float y, float z) override;
void setWorldPosition(float x, float y, float z) override;
void setScale(float x, float y, float z) override;
void setWorldScale(float x, float y, float z) override;
void setEulerAngles(float x, float y, float z) override;
void setRotation(float x, float y, float z, float w) override;
void setWorldRotation(float x, float y, float z, float w) override;
void setActive(bool active) override;
Component *addComponent(std::string name, std::string uuid = "") override;
Renderer *getRenderer();
const Mat4 &getWorldMatrixIT();
void destroy() override;
~Node3D();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void clearNodeFrameFlag() override;
```
