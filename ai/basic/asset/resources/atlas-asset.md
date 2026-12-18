# atlas-asset.h

[engine/core/asset/atlas-asset.h](../../../../engine/core/asset/atlas-asset.h)

```cpp
AtlasAsset(AssetManager *manager);
AtlasAsset(AssetManager *manager, std::string path, std::string name);
void create(std::string &atlasContent);
TextureAsset *getTextureAsset();
const AtlasFrameData &getAtlasFrame(const std::string &frameName);
void destroy() override;
~AtlasAsset();
```
