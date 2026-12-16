# node-2d.h

[engine/core/scene/node-2d.h](../../../../engine/core/scene/node-2d.h)

```cpp
Node2D(const std::string name, const std::string uuid = "");
void setAnchor(float x, float y);
void setSize(float width, float height);
const Vec2 &getAnchor();
const Size &getSize();
const Mat4 &getUIWorldMatrix();
void setPosition(float x, float y, float z) override;
void setWorldPosition(float x, float y, float z) override;
void setScale(float x, float y, float z) override;
void setWorldScale(float x, float y, float z) override;
void setAngle(float angle);
void setEulerAngles(float x, float y, float z) override;
void setRotation(float x, float y, float z, float w) override;
void setWorldRotation(float x, float y, float z, float w) override;
void setActive(bool active) override;
void addSizeLock(ENode2DSizeLock sizeLock);
void removeSizeLock(ENode2DSizeLock sizeLock);
void setSizeLock(ENode2DSizeLock sizeLock);
int getSizeLock();
Component *addComponent(std::string name, std::string uuid = "") override;
Renderer *getRenderer();
bool inHitMask(float x, float y);
bool inHitOnNode(float x, float y);
void destroy() override;
~Node2D();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void clearNodeFrameFlag() override;
```
