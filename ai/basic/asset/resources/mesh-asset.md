# mesh-asset.h

[engine/core/asset/mesh-asset.h](../../../../engine/core/asset/mesh-asset.h)

```cpp
MeshAsset(AssetManager *manager);
MeshAsset(AssetManager *manager, std::string path, std::string name);
void create(std::vector<FMeshPrimitive> primitives);
void createDynamic(std::vector<FMeshPrimitive> primitives);
void updateDynamicSubMesh(int index, FMeshPrimitive &data);
const size_t getSubMeshCount();
BooGfx::GfxMesh *getGfxMesh(int index);
void destroy();
~MeshAsset();
```
