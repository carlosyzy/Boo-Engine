# ui-trail.h

[ui-trail.h](../../../../engine/core/renderer/ui/ui-trail.h)

```cpp
UITrail(std::string name, Node *node, std::string uuid = "");
~UITrail() override;
void play();
void stop();
void setWidth(int width);
void setLifeTime(float lifeTime);
void setColor(Color &color);
void setColor(std::string color);
void setColor(float r, float g, float b, float a);
void setTexture(std::string path);
void setTexture(TextureAsset *texture);
void setTextureAsync(std::string path);
void setAtlasFrame(std::string path, std::string frameName);
void setAtlasFrame(AtlasAsset *atlas, std::string frameName);
void setAtlasFrameAsync(std::string path, std::string frameName);
void setMaterial(std::string material);
void setMaterial(MaterialAsset *material);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void OnDisable() override;
void OnDestroy() override;
```
