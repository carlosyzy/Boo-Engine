# mesh-renderer.h

[mesh-renderer.h](../../../../engine/core/renderer/3d/mesh-renderer.h)

在 Node3D 上挂载 `MeshRenderer`。先 `setMesh(MeshAsset*)`，再按子网格索引调用 `setMaterial(i, material)`。字符串版 `setMesh` 只查缓存。无索引的 `setMaterial`、`getMaterial()` 和 `setTexture` 操作第 0 槽。

通过 `getMaterial(i)` 取得材质后先判空，再设置 `mainTexture`。当前扩容时新增槽可能共享材质指针，逐槽改贴图时注意相互覆盖。手动传入单个网格不会还原 GLB 节点变换或材质映射，完整模型见 [GLBModel](../../components/resources/glb-model.md)。
