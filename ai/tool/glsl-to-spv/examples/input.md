# GLSL 编译输入示例

输入为用户指定的 GLSL 源文件：

- 指定一个 shader 名称且同目录下存在同名 `.vert` 和 `.frag` 时，分别编译两者。
- 指定具体文件时，只编译该文件。
- 不同目录存在同名候选且无法从上下文确定目标时，列出候选并确认。

编译器位于本 skill 的 `resources/bin/`：macOS 使用 `glslang`（缺少执行位时先 `chmod +x`），Windows 使用 `glslangValidator.exe`。参数：`.vert` 用 `-S vert`，`.frag` 用 `-S frag`，`-V` 生成 Vulkan SPIR-V。
