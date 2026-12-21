# glb-asset.h

[engine/core/asset/glb-asset.h](../../../../engine/core/asset/glb-asset.h)

```cpp
GLBAsset(AssetManager *manager);
GLBAsset(AssetManager *manager, std::string path, std::string name);
void create(const std::vector<uint8_t> &bytes);
const FAssetModelNode &getRoot();
const std::vector<MeshAsset *> &getMeshAssets();
const std::vector<TextureAsset *> &getTextureAssets();
const std::vector<FAssetGlftMaterial *> &getMaterialAssets();
const std::vector<SkeletonAsset *> &getSkeletonAssets();
const std::vector<AnimationAsset *> &getAnimationAssets();
void destroy() override;
~GLBAsset();
```

业务通过 `assetManager->loadAsset(path)` 取得资源。遍历 `getRoot().children`，每个节点包含局部矩阵 `local`、网格标识 `meshUuid`、材质索引 `materialIndexs` 和下级 `children`。材质列表是导入数据，渲染用的 `MaterialAsset` 由 [GLBModel](../../components/resources/glb-model.md) 配置。
