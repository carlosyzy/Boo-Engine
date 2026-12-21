# SkinnedMeshRenderer 蒙皮渲染

源码：`engine/core/renderer/3d/skinned-mesh-renderer.h`。

继承 MeshRenderer。公开配置：`setSkeleton(std::string path)`、`setSkeleton(SkeletonAsset*)`、`setSkeletonRoot(Node3D*)`。GLBModel 会为带 skin 的网格创建该组件并设置骨架根；普通网格仍使用 MeshRenderer。通常无需手动拆装 GLB 骨架。

SkeletonAsset 保存关节名称、路径与 inverseBindMatrix；Animation 负责更新节点 TRS，渲染器负责绑定关节及上传蒙皮矩阵。不要在业务中直接调用 Render、LateUpdate 或内部绑定函数。自定义材质需匹配引擎的蒙皮 shader 数据布局。
