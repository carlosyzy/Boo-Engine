# Asset API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

MaterialAsset 的声明见 [material](../../graphics/resources/material.md)。

[GLBAsset](glb-asset.md)

## asset-manager.h

[engine/core/asset/asset-manager.h](../../../../engine/core/asset/asset-manager.h)

```cpp
AssetManager(FileLoader* loader);
void setMaxLoadCount(int count);
const json& getSetting();
Asset* loadAsset(const std::string& path);
int asyncLoadAsset(const std::string& path, std::function<void(Asset*)> callback);
int asyncLoadAssets( const std::vector<std::string>& paths, std::function<void(std::vector<Asset*>)> completeCallback);
int asyncLoadAssets( const std::vector<std::string>& paths, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset*>)> completeCallback);
int asyncLoadAssetDir( const std::string& path, std::function<void(std::vector<Asset*>)> completeCallback);
int asyncLoadAssetDir( const std::string& path, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset*>)> completeCallback);
void removeAsyncLoadCall(int taskID);
Asset* getAsset(const std::string& path, bool loadIfNotFound = false);
void unloadAsset(const std::string& path);
MaterialAsset* cloneMaterial(MaterialAsset* material);
~AssetManager();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
AssetLoad* getAssetsLoad();
AssetCache* getAssetsCache();
FileLoader* getFileLoader();
MeshAsset* newMesh();
void update(float deltaTime);
```
