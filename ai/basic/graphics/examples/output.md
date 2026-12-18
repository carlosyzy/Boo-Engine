# Graphics 输出说明

## 材质

- `getAsset("materials/example.mtl", true)` 返回 `MaterialAsset*`，`create` 已按 JSON 完成 `layer` / `type` / 着色器 / 属性 / 纹理的设置。
- `setProperty` 写入着色器属性值，`setTexture` 绑定纹理槽。
- `sprite->setMaterial(material)` 后，精灵使用该材质渲染；`setMaterial(Boo::AssetBuiltinMaterial::UI)` 使用引擎内置 UI 材质。
- 内置常量定义在 `core/asset/asset-manager.h`：材质 `AssetBuiltinMaterial::UI`、`UIMaskAdd`、`UIMaskSub`、`UITrail`、`Unlit`，着色器 `AssetBuiltinShader::*`，纹理 `AssetBuiltinTexture::*`。

## 着色器

- 编译成功后生成 `blink.frag.spv`，为 Vulkan SPIR-V 二进制；编译失败时 glslang 输出错误行号和原因，不生成产物。
- 使用该材质的精灵按 `uTime × uSpeed` 的正弦值在 0 到 1 之间闪烁，并乘以 `uTint` 颜色。
- `setProperty("uTime", v)` 在下一次绘制时生效；传入未在 `properties` 中声明的名称或类型不匹配时不生效。
- 片元着色器不采样图集裁剪参数时，该材质不保留内置 UI 着色器的图集边缘裁剪效果。
