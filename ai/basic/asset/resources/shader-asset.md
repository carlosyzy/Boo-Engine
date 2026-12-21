# shader-asset.h

[engine/core/asset/shader-asset.h](../../../../engine/core/asset/shader-asset.h)

`ShaderAsset` 由 `.spv` 文件加载得到，也可通过 `builtin::ui.vert` 等内置路径取得。`.vert` / `.frag` 虽被识别，但当前创建函数返回 `nullptr`，需先用 [GLSL to SPV](../../../tool/glsl-to-spv/SKILL.md) 离线编译。材质引用着色器的方式见 [Material](../../graphics/SKILL.md)。

```cpp
ShaderAsset(AssetManager *manager);
ShaderAsset(AssetManager *manager, std::string path, std::string name);
void create(const std::vector<uint32_t> &data);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void create(const EShaderType type, const std::string &glslData, const std::map<std::string, int> &macros);
```
