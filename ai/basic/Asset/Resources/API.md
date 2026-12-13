# Asset API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## asset-manager.h

[common/engine/core/asset/asset-manager.h](../../../../engine/core/asset/asset-manager.h)

```cpp
AssetManager();
void init();
const std::string &getAssetsRoot();
void setMaxLoadCount(int count);
AssetLoad *getAssetsLoad();
AssetCache *getAssetsCache();
Asset *loadAsset(const std::string &path);
int asyncLoadAsset(const std::string &path, std::function<void(Asset *)> callback);
int asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(std::vector<Asset *>)> completeCallback);
int asyncLoadAssets(const std::vector<std::string> &paths, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback);
int asyncLoadAssetDir(const std::string &path, std::function<void(std::vector<Asset *>)> completeCallback);
int asyncLoadAssetDir(const std::string &path, std::function<void(int, int)> progressCallback, std::function<void(std::vector<Asset *>)> completeCallback);
void removeAsyncLoadCall(int taskID);
Asset *getAsset(const std::string &path, bool loadIfNotFound = false);
void unloadAsset(const std::string &path);
void update(float deltaTime);
~AssetManager();
```

## atlas-asset.h

[common/engine/core/asset/atlas-asset.h](../../../../engine/core/asset/atlas-asset.h)

```cpp
AtlasAsset();
AtlasAsset(std::string path, std::string name);
void create(std::string &atlasContent);
TextureAsset *getTextureAsset();
const AtlasFrameData &getAtlasFrame(std::string frameName);
void destroy() override;
~AtlasAsset();
```

## json-asset.h

[common/engine/core/asset/json-asset.h](../../../../engine/core/asset/json-asset.h)

```cpp
JsonAsset();
JsonAsset(std::string path, std::string name);
void create(const std::string &originalData);
const json& getJson();
void destroy() override;
```

## bmfont-asset.h

[common/engine/core/asset/bmfont-asset.h](../../../../engine/core/asset/bmfont-asset.h)

```cpp
BMFontAsset();
BMFontAsset(std::string path, std::string name);
void create(std::string bmFontContent);
const int getFontSize();
BMGlyphData getGlyphData(wchar_t ch);
const float getCharWidth(wchar_t ch);
const float getLineHeight();
TextureAsset * getTexture();
const int getTextureWidth();
const int getTextureHeight();
void destroy() override;
~BMFontAsset();
```

## glb-asset.h

[common/engine/core/asset/glb-asset.h](../../../../engine/core/asset/glb-asset.h)

```cpp
GLBAsset();
GLBAsset(std::string path, std::string name);
void create(const std::vector<uint8_t> &bytes);
const FAssetModelNode &getRoot();
const std::vector<MeshAsset *> &getMeshs();
const std::vector<TextureAsset *> &getTextures();
const std::vector<FAssetGlftMaterial *> &getMaterials();
void destroy() override;
~GLBAsset();
```

## texture-asset.h

[common/engine/core/asset/texture-asset.h](../../../../engine/core/asset/texture-asset.h)

```cpp
TextureAsset();
TextureAsset(std::string path, std::string name);
void create(int width, int height, int channels,std::vector<uint8_t> pixelsVector, ETextureFormat format);
void createDynamic(int width, int height, int channels,std::vector<uint8_t> pixelsVector, ETextureFormat format);
void create(const unsigned char *data, size_t size);
BooGfx::GfxTexture *getGfxTexture();
void destroy() override;
```

## material-asset.h

[common/engine/core/asset/material-asset.h](../../../../engine/core/asset/material-asset.h)

```cpp
MaterialAsset();
MaterialAsset(std::string path, std::string name);
void create(const json &materialData);
void create(MaterialAsset *mtl);
void sync(MaterialAsset *mtl);
const json &getOriginData();
void setRenderType(ERendererType renderType);
void setVertexShader(ShaderAsset *vertex);
void setFragmentShader(ShaderAsset *fragment);
void setVertexShader(const std::string &vert);
void setFragmentShader(const std::string &frag);
void setModelWorldMatrix(const std::array<float, 16> &modelMatrix);
void setModelWorldMatrixIT(const std::array<float, 16> &modelMatrixIT);
void setUIColor(float r, float g, float b, float w);
void setUIAtlasFrame(float &sourceX, float &sourceY, float &sourceWidth, float &sourceHeight, float &colorX, float &colorY, float &colorWidth, float &colorHeight);
void setTexture(const std::string &texturePath);
void setTexture(TextureAsset *texture);
void setTexture(const std::string &name, const std::string &path);
void setTexture(const std::string &name, TextureAsset *texture);
const std::vector<TextureAsset *> getTextures();
void setRenderTexture(BooGfx::GfxRenderTexture *renderTexture);
void setRenderTexture(const std::string &name, BooGfx::GfxRenderTexture *renderTexture);
void setProperty(const std::string &name, const std::string &type, const json &value);
void setProperty(const std::string &name, int value);
void setProperty(const std::string &name, float value);
void setProperty(const std::string &name, float x, float y);
void setProperty(const std::string &name, float x, float y, float z);
void setProperty(const std::string &name, float x, float y, float z, float w);
void setCullMode(ERendererCullMode cullMode);
BooGfx::GfxMaterial *getGfxMaterial();
virtual void destroy() override;
```

## mesh-asset.h

[common/engine/core/asset/mesh-asset.h](../../../../engine/core/asset/mesh-asset.h)

```cpp
MeshAsset();
MeshAsset(std::string path, std::string name);
void create(std::vector<FMeshPrimitive> primitives);
void createDynamic(std::vector<FMeshPrimitive> primitives);
void updateDynamicSubMesh(int index, FMeshPrimitive &data);
const size_t getSubMeshCount();
BooGfx::GfxMesh *getGfxMesh(int index);
void destroy();
~MeshAsset();
```
