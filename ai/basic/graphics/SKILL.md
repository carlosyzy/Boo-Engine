---
name: graphics
description: 配置 JSON 材质、纹理槽与属性，并编写和编译 GLSL 着色器。
---

# Graphics

材质把着色器、纹理、属性和渲染状态组织为一个可复用资源，由 `MaterialAsset` 承载，通过 `Boo::assetManager->getAsset(path, true)` 取得后交给渲染组件的 `setMaterial`。着色器只加载预编译的 SPIR-V，由 `ShaderAsset` 承载。

## 材质

`.mtl` 是 JSON 文件，核心字段为 `layer`、`type`、`vert` / `frag`、`properties`、`textures`，完整字段与取值见 [材质](resources/material.md)。

- 内置材质通过 `AssetBuiltinMaterial::UI` 等常量引用，不需要加载文件。
- 运行时用 `setProperty(name, ...)` 修改已声明的属性，用 `setTexture` 绑定纹理槽。

## 着色器

- `#version 450`，顶点着色器用 `-S vert` 编译，片元着色器用 `-S frag` 编译，产物为 `.spv`。
- 顶点输入、Uniform 缓冲和纹理槽使用固定布局，内置着色器的写法见 [着色器](resources/shader.md)。
- 材质属性通过 push constant 传入，只能写在片元着色器中，接收块的声明顺序必须与材质 `properties` 一致。

使用步骤：

1. 编写 `.vert` 和 `.frag`，或复用内置顶点着色器 `builtin::ui.vert` 只写片元着色器。
2. 用 [GLSL to SPV](../../tool/glsl-to-spv/SKILL.md) 编译，产物放在项目 assets 目录下。
3. 在材质 `.mtl` 的 `vert` / `frag` 字段填写着色器路径，并在 `properties` 中声明着色器用到的属性。
4. 运行时用 `MaterialAsset::setProperty` 更新属性值。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [材质](resources/material.md)：MaterialAsset 接口、`.mtl` 字段、内置材质、push constant 的材质侧。
- [着色器](resources/shader.md)：编写约定、编译、内置着色器、push constant 的着色器侧。
- [踩坑记录](resources/pitfalls.md)：材质格式、纹理绑定、共享材质与着色器编译。
- [ui.mtl.json](templates/ui.mtl.json)：内置 UI 材质的 JSON 模板。
- [blink.frag](templates/blink.frag)：带 push constant 的片元着色器模板。
- [Renderer](../renderer/SKILL.md)：使用材质的渲染组件。
- [Asset](../asset/SKILL.md)：资源加载与内置资源常量。

3D图形资源见 [3D 内置 Shader](resources/shader-builtin-3d.md) 与 [3D 内置材质](resources/material-builtin-3d.md)，不要套用 UI 顶点输入布局。
