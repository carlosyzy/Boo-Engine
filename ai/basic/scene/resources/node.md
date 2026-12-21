# node.h

[engine/core/scene/node.h](../../../../engine/core/scene/node.h)

```cpp
ENodeLayer getLayer() const;
const std::string &getUuid() const;
void setName(const std::string &name);
const std::string &getName() const;
int getGroupId() const;
void setGroupId(int groupId);
bool getValid() const;
virtual void setPosition(float x, float y, float z);
Vec3 getPosition() const;
virtual void setWorldPosition(float x, float y, float z);
Vec3 getWorldPosition();
virtual void setRotation(float x, float y, float z, float w);
Quat getRotation() const;
virtual void setWorldRotation(float x, float y, float z, float w);
Quat getWorldRotation();
virtual void setScale(float x, float y, float z);
Vec3 getScale() const;
virtual void setWorldScale(float x, float y, float z);
Vec3 getWorldScale();
virtual void setEulerAngles(float x, float y, float z);
Vec3 getEulerAngles() const;
void setMatrix(const Mat4 &matrix);
const Mat4 &getWorldMatrix();
void addChild(Node *node);
void removeChild(Node *node);
void removeFromParent();
std::vector<Node *> &getChildren();
Node *getChildByName(std::string name);
Node *getParent();
void destroyAllChildren();
virtual void destroy();
virtual void setActive(bool active);
bool getActive() const;
const bool getActiveInHierarchy() const;
virtual Component *addComponent(std::string name, std::string uuid = "");
Component *getComponent(const std::string &name);
std::vector<Component *> &getComponents();
void removeComponent(Component *component);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void setUuid(const std::string &uuid);
const Mat4 &getLocalMatrix() const;
bool hasFrameTransformFlag();
virtual void clearNodeFrameFlag();
void setParent(Node *parent);
void _destroyAfter();
void _setActiveInHierarchy(bool active);
```
