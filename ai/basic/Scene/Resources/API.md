# Scene API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## scene.h

> **Scene 不可被继承**：引擎场景类型，业务代码禁止 `class Xxx : public Scene`；直接实例化并 openScene。

[common/engine/core/scene/scene.h](../../../../engine/core/scene/scene.h)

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
void launch();
Component *addComponent(std::string name, std::string uuid = "") override;
void update(float deltaTime) override;
void lateUpdate(float deltaTime) override;
void clearNodeFrameFlag() override;
void destroy() override;
~Scene();
```

## node.h

> **Node 不可被继承**（Node2D/Node3D 同理）：节点由引擎管理生命周期，业务行为通过挂载 Component 实现，禁止继承出子类。

[common/engine/core/scene/node.h](../../../../engine/core/scene/node.h)

```cpp
const ENodeLayer getLayer() const;
const std::string &getUuid() const;
void setUuid(const std::string &uuid);
void setName(const std::string &name);
const std::string &getName() const;
int getGroupId() const;
void setGroupId(int groupId);
bool getValid() const;
virtual void setPosition(float x, float y, float z);
const Vec3 &getPosition();
virtual void setWorldPosition(float x, float y, float z);
const Vec3 &getWorldPosition();
virtual void setRotation(float x, float y, float z, float w);
const Quat &getRotation();
virtual void setWorldRotation(float x, float y, float z, float w);
const Quat &getWorldRotation();
virtual void setScale(float x, float y, float z);
const Vec3 &getScale();
virtual void setWorldScale(float x, float y, float z);
const Vec3 &getWorldScale();
virtual void setEulerAngles(float x, float y, float z);
const Vec3 &getEulerAngles();
void setMatrix(const Mat4 &matrix);
const Mat4 &getLocalMatrix();
const Mat4 &getWorldMatrix();
const bool hasFrameTransformFlag() const;
virtual void clearNodeFrameFlag();
void addChild(Node *node);
void removeChild(Node *node);
void removeFromParent();
std::vector<Node *> &getChildren();
Node *getChildByName(std::string name);
void setParent(Node *parent);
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
virtual void update(float deltaTime);
virtual void lateUpdate(float deltaTime);
```

## node-2d.h

> **Node2D 不可被继承**：引擎节点类型，业务代码禁止 `class Xxx : public Node2D`；直接实例化，自定义行为写成 Component 挂载。

[common/engine/core/scene/node-2d.h](../../../../engine/core/scene/node-2d.h)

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
void update(float deltaTime) override;
void lateUpdate(float deltaTime) override;
void clearNodeFrameFlag() override;
void destroy() override;
~Node2D();
```

## node-3d.h

> **Node3D 不可被继承**：引擎节点类型，业务代码禁止 `class Xxx : public Node3D`；直接实例化，自定义行为写成 Component 挂载。

[common/engine/core/scene/node-3d.h](../../../../engine/core/scene/node-3d.h)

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
void update(float deltaTime) override;
void lateUpdate(float deltaTime) override;
void clearNodeFrameFlag() override;
void destroy() override;
~Node3D();
```

## node-type.h

[common/engine/core/scene/node-type.h](../../../../engine/core/scene/node-type.h)

注册宏与枚举定义见源码及模块Skill。
