---
name: atlas
description: 将散图打包为纹理图集，整理打包配置、转换 Boo Engine atlas 描述并校验裁剪与资源引用。适用于不同项目的资源制作和更新。
---

# 图集制作

输入为散图目录、排除清单、输出目录与名称、目标运行时及纹理尺寸限制，输出为 PNG 和与目标运行时匹配的描述文件。路径、资源分组、排除名单均由调用项目提供。

本 skill 提供制作流程与格式契约，不附带可执行打包器。使用已安装的 TexturePacker CLI 或项目选定的等效工具，先核实其版本、可执行路径和参数支持，再记录可复现命令。

## 工作流程

1. 读取[打包流程](resources/workflow.md)，确定输入清单、输出位置、配置和需要独立加载的大图。
2. 面向 Boo Engine 时读取[格式与兼容性](resources/format.md)，核对目标版本实际读取的字段。
3. 默认采用禁旋转、透明裁剪、单页输出；起始参数见 [输入示例](examples/input.md)。
4. 在独立暂存目录完成排布、转换和校验，通过后成对发布 PNG 与描述文件，保留散图源文件。
5. 按 [输出示例](examples/output.md) 交付命令或配置、产物位置与检查结果。

## 示例

- [输入](examples/input.md)
- [输出](examples/output.md)

## 参考

- [打包流程](resources/workflow.md)
- [格式与兼容性](resources/format.md)
- [踩坑记录](resources/pitfalls.md)
- [Renderer](../../basic/renderer/SKILL.md)：运行时加载与切换单图引用。
