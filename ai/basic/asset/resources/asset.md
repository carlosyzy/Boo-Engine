# asset.h

[engine/core/asset/asset.h](../../../../engine/core/asset/asset.h)

所有资源类型的基类，加载得到的 `Asset*` 可直接调用以下接口，再用 `dynamic_cast` 转成具体类型。

```cpp
const std::string &getUuid();
const std::string &getName();
const std::string &getPath();
void setIsPerpetual(bool &isPerpetual);
const bool &getIsPerpetual();
void destroy();
```

`EAssetType` 枚举定义在同一头文件：None、Texture、Audio、Font、Shader、Material、Scene、GLTF、GLB、Mesh、BMFont、Json、Atlas。

引擎内部接口，由引擎调用，业务不要调用：

```cpp
Asset(AssetManager *manager);
Asset(AssetManager *manager, std::string path, std::string name);
```
