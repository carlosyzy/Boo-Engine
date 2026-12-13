# Renderer API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## camera.h

[common/engine/core/renderer/camera.h](../../../../engine/core/renderer/camera.h)

```cpp
Camera(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void setPriority(int priority);
int getPriority();
void setGroupIDs(int groupIDs);
void addGroupID(int groupID);
void addGroupID(ENodeGroup groupID);
int getGroupIDs();
void setProjection(ECameraProjection projection);
void resize(const int width, const int height);
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void renderRT(const std::string &cameraId);
void Render();
void OnDisable() override;
void OnDestroy() override;
~Camera() override;
```

## ui-sprite.h

[common/engine/core/renderer/ui/ui-sprite.h](../../../../engine/core/renderer/ui/ui-sprite.h)

```cpp
UISprite(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void setColor(Color &color);
void setColor(std::string color);
void setAlpha(float alpha);
void setColor(float r, float g, float b, float a);
void setSizeMode(ESizeMode sizeMode);
void setTexture(std::string path);
void setTexture(TextureAsset* texture);
void setTextureAsync(std::string path);
void setAtlasFrame(std::string path, std::string frameName);
void setAtlasFrame(AtlasAsset* atlas, std::string frameName);
void setAtlasFrameAsync(std::string path, std::string frameName);
void setMaterial(std::string material);
void setMaterial(MaterialAsset *material);
MaterialAsset* getMaterial();
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void OnDisable() override;
void OnDestroy() override;
~UISprite() override;
```

## ui-bmfont-text.h

[common/engine/core/renderer/ui/ui-bmfont-text.h](../../../../engine/core/renderer/ui/ui-bmfont-text.h)

```cpp
UIBMFontText(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void setBMFont(std::string path);
void setBMFont(BMFontAsset *bmFont);
void setText(const std::string &text);
void setText(const std::wstring &text);
void setText(const wchar_t *text);
const std::wstring &getText();
void setSize(int fontSize);
const int &getSize();
void setLineHeight(int lineHeight);
const int &getLineHeight();
void setColor(Color &color);
void setColor(std::string color);
void setColor(float r, float g, float b, float a);
void setAlpha(float alpha);
void setMaterial(std::string material);
void setMaterial(MaterialAsset *material);
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void OnDisable() override;
void OnDestroy() override;
~UIBMFontText() override;
```

## ui-mask.h

[common/engine/core/renderer/ui/ui-mask.h](../../../../engine/core/renderer/ui/ui-mask.h)

```cpp
UIMask(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void lateRender(Camera *camera);
void OnDisable() override;
void OnDestroy() override;
~UIMask() override;
```

## ui-particle.h

[common/engine/core/renderer/ui/ui-particle.h](../../../../engine/core/renderer/ui/ui-particle.h)

```cpp
UIParticle(std::string name, Node *node, std::string uuid = "");
~UIParticle() override;
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void lateRender(Camera *camera);
void OnDisable() override;
void OnDestroy() override;
void setAutoPlay(bool autoPlay);
bool getAutoPlay() const;
void setIsLoop(bool isLoop);
bool getIsLoop() const;
void setSpaceNode(Node2D* spaceNode);
Node2D* getSpaceNode() const;
void setEmitterMode(EmitterMode emitterMode);
EmitterMode getEmitterMode() const;
void setEmitterShape(EmitterShape emitterShape);
EmitterShape getEmitterShape() const;
void setStartDelay(float startDelay);
float getStartDelay() const;
void setLifeTime(float minLifeTime, float maxLifeTime);
float *getLifeTime();
void setEmissionRate(int emissionRate);
int getEmissionRate() const;
void setTotalParticle(int totalParticle);
int getTotalParticle();
void setStartColor(Color minColor, Color maxColor);
Color *getStartColor();
void setEndColor(Color minColor, Color maxColor);
Color *getEndColor();
void setStartSize(float minSize, float maxSize);
float *getStartSize();
void setEndSize(float minSize, float maxSize);
float *getEndSize();
void setStartSpeed(float minSpeed, float maxSpeed);
float *getStartSpeed();
void setStartAngle(float minAngle, float maxAngle);
float *getStartAngle();
void setRotation(float minRotation, float maxRotation);
float *getRotation();
void setDuration(float duration);
float getDuration();
void setTexture(std::string texture);
void setTexture(TextureAsset* texture);
void play();
void stop();
```

## mesh-renderer.h

[common/engine/core/renderer/3d/mesh-renderer.h](../../../../engine/core/renderer/3d/mesh-renderer.h)

```cpp
MeshRenderer(std::string name, Node *node, std::string uuid = "");
void OnAwake() override;
void OnEnable() override;
void setMesh(std::string meshUuid);
void setMesh(MeshAsset *meshAsset);
void setMaterial(std::string materialName);
void setMaterial(MaterialAsset *materialAsset);
void setMaterial(int index, std::string materialName);
void setMaterial(int index, MaterialAsset *materialAsset);
void setTexture(std::string path);
void setTexture(TextureAsset *texture);
MaterialAsset *getMaterial();
MaterialAsset *getMaterial(int index);
std::vector<MaterialAsset *> getMaterials();
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera);
void OnDisable() override;
void OnDestroy() override;
~MeshRenderer() override;
```
