# ui-sprite.h

[engine/core/renderer/ui/ui-sprite.h](../../../../engine/core/renderer/ui/ui-sprite.h)

```cpp
UISprite(std::string name, Node *node, std::string uuid = "");
void setColor(Color &color);
void setColor(std::string color);
void setAlpha(float alpha);
void setColor(float r, float g, float b, float a);
void setSizeMode(ESizeMode sizeMode);
void setTexture(std::string path);
void setTexture(TextureAsset *texture);
void setTextureAsync(std::string path);
void setAtlasFrame(std::string path, std::string frameName);
void setAtlasFrame(AtlasAsset *atlas, std::string frameName);
void setAtlasFrameAsync(std::string path, std::string frameName);
void setMaterial(std::string material);
void setMaterial(MaterialAsset *material);
MaterialAsset *getMaterial();
~UISprite() override;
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
