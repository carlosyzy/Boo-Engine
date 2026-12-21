# 3D 内置材质

[源码配置](../../../../engine/core/asset/builtin/asset-builtin-material-unlit.h)。

builtin::unlit.mtl：layer=1，type=0，深度测试与写入开启，depthCompareOp=1，cullMode=0，stencilTest=0，colorBlend=1。顶点 / 片元引用 builtin::unlit.vert / builtin::unlit.frag；纹理槽 mainTexture，properties 默认空。

通过 MeshRenderer::setMaterial(path) 或 setMaterial(index,path) 使用；GLBModel 的 mtlPath 可覆盖默认材质。自定义材质遵循现有 JSON 格式并提供兼容 3D 或蒙皮布局的 Shader。
