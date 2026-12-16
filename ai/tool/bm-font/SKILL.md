---
name: bm-font
description: 从字体文件或单字图片制作 BMFont 位图字体，维护字符集、字形映射、排版度量、打包及缺字校验。适用于不同项目和字体风格。
---

# 位图字体制作

输入为字体文件或单字图片、目标字符集、生成字号、排版规则及输出位置；输出为 BMFont 描述 `.fnt`、PNG 和预览。字体风格、字符清单、文件名、路径和预览文本由调用项目配置，详见 [输入示例](examples/input.md)。

本 skill 提供制作流程与格式契约，不附带生成器或字体二进制文件。可使用现有生成器或 BMFont 导出工具；Python 字体渲染流程通常需要 Pillow，字体结构和覆盖检查可用 fontTools。

## 工作流程

1. 明确输入模式、字符来源、目标运行时、最大显示字号、纹理上限和字体授权，见 [输入示例](examples/input.md)。
2. 通过脚本比较需要显示的 Unicode 码点、映射和字体覆盖，输出缺失项。
3. 按 [格式与度量](resources/format.md) 确定基线、行高和步进，再渲染或导入字形；统一全局缩放。
4. 紧致打包并生成描述及预览；字符集、字体或规格变化时全量重建相应产物。
5. 校验覆盖率、重复映射、字符数量、纹理边界、空格和排版，成对发布 `.fnt` 与 PNG，见 [输出示例](examples/output.md)。

默认采用白色 RGB、透明背景、单页字库，便于运行时着色。详细步骤见 [制作流程](resources/workflow.md)。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [制作流程](resources/workflow.md)
- [格式与度量](resources/format.md)
- [踩坑记录](resources/pitfalls.md)
- [Renderer](../../basic/renderer/SKILL.md)：Boo Engine 加载和显示位图字体。
