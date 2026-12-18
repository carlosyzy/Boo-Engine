---
name: glsl-to-spv
description: 使用随 skill 提供的 glslang 将用户指定的 GLSL .vert 或 .frag 文件离线编译为 Vulkan SPIR-V。用于生成或更新着色器旁的 .spv 文件，并报告编译错误及修复建议。
---

# GLSL 编译为 SPIR-V

1. 定位用户指定的源文件。若用户指定一个 shader 名称且同目录下存在同名的 `.vert` 和 `.frag`，分别编译两者。若指定了具体文件，只编译该文件。不同目录存在同名候选且无法从上下文确定目标时，列出候选并确认。
2. 按执行命令的实际平台选择编译器，路径相对于本 `SKILL.md` 所在目录。Windows 使用 `resources/bin/glslangValidator.exe`，macOS 使用 `resources/bin/glslang`。macOS 若缺少执行位，运行 `chmod +x "<编译器绝对路径>"`。其他平台或二进制无法启动时，报告实际原因。编译仅使用随附的二进制。
3. `.vert` 使用 `-S vert`，`.frag` 使用 `-S frag`。用 `-V` 生成 Vulkan SPIR-V。最终输出位于源文件旁，在完整文件名后追加 `.spv`，例如 `ui.vert.spv`。
4. 从源文件所在目录运行命令，对路径加引号。先输出到源文件同目录下的唯一临时文件，编译器退出码为 0 且生成了非空文件后，再移动到最终路径并替换已有产物。失败时清理本次临时文件，保留已有产物。多个文件独立编译并逐项报告。

macOS 命令示例（用实际绝对路径和唯一临时文件名替换示例值）：

```sh
"/path/to/glsl-to-spv/resources/bin/glslang" -V -S vert "ui.vert" -o "ui.vert.spv.tmp"
```

Windows PowerShell 命令示例：

```powershell
& "C:/path/to/glsl-to-spv/resources/bin/glslangValidator.exe" -V -S frag "ui.frag" -o "ui.frag.spv.tmp"
```

完整输入输出说明见 [输入示例](examples/input.md) 与 [输出示例](examples/output.md)。编译产物的运行时使用方式见 [Material](../../basic/graphics/SKILL.md)。

编译成功时报告生成的文件路径。失败时展示编译器的错误输出，保留文件名、行号和诊断原文，并结合相关源码给出具体修复建议。只有用户明确要求修改时才编辑 GLSL 源文件。
