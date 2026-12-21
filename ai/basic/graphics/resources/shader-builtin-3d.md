# 3D 内置 Shader

源码：[Unlit 顶点](../../../../engine/core/asset/builtin/asset-builtin-shader-unlit-vert.h)、[Unlit 片元](../../../../engine/core/asset/builtin/asset-builtin-shader-unlit-frag.h)。

内置路径 builtin::unlit.vert / builtin::unlit.frag，配套 builtin::unlit.mtl。用于 MeshRenderer 和 SkinnedMeshRenderer；不是完整 PBR 管线。

顶点 location：0 位置、1 法线、2/3/4 三组 UV、5 颜色、6 切线、7–10 世界矩阵、11–14 逆转置矩阵。set 0 的 binding 0 为场景 UBO，binding 1 为蒙皮数据，binding 2 为主纹理。不要照搬 UI 顶点布局。GLBModel 自动创建普通或蒙皮渲染器，业务通常无需直接管理这些 buffer。
