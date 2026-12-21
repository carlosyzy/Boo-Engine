# ui-particle.h

[engine/core/renderer/ui/ui-particle.h](../../../../engine/core/renderer/ui/ui-particle.h)

```cpp
UIParticle(std::string name, Node *node, std::string uuid = "");
~UIParticle() override;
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
