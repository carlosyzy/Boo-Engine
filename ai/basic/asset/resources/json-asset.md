# json-asset.h

[engine/core/asset/json-asset.h](../../../../engine/core/asset/json-asset.h)

```cpp
JsonAsset(AssetManager *manager);
JsonAsset(AssetManager *manager, std::string path, std::string name);
void create(const std::string &originalData);
const json& getJson();
void destroy() override;
~JsonAsset() {}
```
