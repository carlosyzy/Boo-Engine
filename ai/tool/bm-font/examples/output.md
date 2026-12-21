# 位图字体制作输出示例

## 产物

- `<name>.fnt`：BMFont 文本描述，格式见 [格式与度量](../resources/format.md)。
- `<name>.png`：字形图集，`scaleW` / `scaleH` 与 PNG 尺寸一致。
- 预览图：按 `.fnt` 的偏移和 `xadvance` 排版的样张。

`.fnt` 示例：

```text
info face="sample" size=72 padding=0,0,0,0 spacing=1,1
common lineHeight=72 base=58 scaleW=128 scaleH=128 pages=1
page id=0 file="sample.png"
chars count=2
char id=32 x=0 y=0 width=0 height=0 xoffset=0 yoffset=0 xadvance=24 page=0 chnl=15
char id=48 x=1 y=1 width=18 height=37 xoffset=2 yoffset=8 xadvance=22 page=0 chnl=15
```

## 交付说明

- 生成命令或配置、缺字报告及预览。
- 覆盖率、重复映射、字符数量、纹理边界、空格和排版的校验结果。
- 目标运行时未验证时明确说明。

## 运行时接入

Boo Engine 通过 `BMFontAsset` 加载 `.fnt`，显示方式见 [Renderer](../../../basic/renderer/SKILL.md)；接入差异见 [踩坑记录](../resources/pitfalls.md)。
