# BMFont 格式与排版度量

## 文本格式

以下示例包含一个空格和一个数字，字段顺序兼顾当前 Boo 文本解析器：

```text
info face="sample" size=72 padding=0,0,0,0 spacing=1,1
common lineHeight=72 base=58 scaleW=128 scaleH=128 pages=1
page id=0 file="sample.png"
chars count=2
char id=32 x=0 y=0 width=0 height=0 xoffset=0 yoffset=0 xadvance=24 page=0 chnl=15
char id=48 x=1 y=1 width=18 height=37 xoffset=2 yoffset=8 xadvance=22 page=0 chnl=15
```

| 字段 | 含义 |
|---|---|
| `info size` | 生成字号，运行时通常以“显示字号 / 生成字号”缩放 |
| `lineHeight` | 设计行高，不等于每个字形的像素高度 |
| `base` | 行顶到基线的距离，应与字形偏移采用同一度量体系 |
| `scaleW/scaleH` | 图集像素尺寸，必须与 PNG 一致 |
| `page id/file` | 页号和相对描述文件的纹理路径 |
| `chars count` | 字符条目数，含显式空格条目 |
| `char id` | Unicode 码点，如 48 为 `0`，不是 UTF-8 字节或图片序号 |
| `x/y/width/height` | 紧致字形在图集内的矩形 |
| `xoffset/yoffset` | 字形相对排版光标及行顶的绘制偏移，裁掉透明边后仍需保留 |
| `xadvance` | 光标移至下一字符的距离，与紧致字形宽度不同 |
| `page/chnl` | 所在纹理页和通道信息；普通单页 RGBA 导出可用 `page=0 chnl=15` |

`padding` 描述真实的字形周边填充，`spacing` 描述打包间距；只在头部填写数值不会自动生成边缘像素或修复串色。cell 的透明留边、纹理间距和排版字距是三种不同数据。

基本排版为：查 `id` → 取纹理矩形 → 在 `cursorX+xoffset`、`lineTop+yoffset` 绘制 → `cursorX += xadvance`；换行按行高推进。换行符不需要可见字形，空格可用零尺寸字形加步进表达。

## 从原方案提炼的可选参数化规则

这些规则适合特定窄体艺术字效果，可作为预设，不是 BMFont 的通用要求：

- 生成字号为 `S`，cell 高 `S`，宽 `W=round(0.69×S)`；上下各预留 `0.1×S`，字形区高 `0.8×S`。
- 在 300px 渲染下测量最宽字 `maxWidth` 和最高字 `maxHeight`，统一缩放 `scale=min(W/maxWidth, 0.8×S/maxHeight)`。
- 参考字在字形区垂直居中，其余字按 bbox 顶差保留相对位置：`yoffset=round((glyphTop-refTop)×scale + 0.1×S + (0.8×S-refHeight×scale)/2)`。这与将所有字的 bbox 顶直接对齐不同；最终仍需检查是否越界。
- 可取 `lineHeight=S`、`base=round(0.8×S)`；例如 S=72 时 cell 为 50×72，base=58。任意字体不应直接套用这个基线。
- 汉字/全角可采用固定 `xadvance=W`，水平居中；ASCII 可采用 `xoffset=max(1,round(3×W/69))`，`xadvance=inkWidth+max(2,round(6×W/69))`。原脚本以 `id>=128` 近似全角，只适合有限字符集，其他语言需按实际字符宽度或字体度量分类。
- 比例字体优先保留字体自身 advance/bearing；数字等宽、字距和空格宽度可单独配置，不要把 art preset 的 cell 宽当作所有语言的字符宽。

白色字形可以运行时染色；彩色字形或预烘焙描边要确认材质效果和额外 padding。普通位图字体的这套流程不等同于 SDF/MSDF。

## Boo Engine 接入差异

以当前 [BMFontAsset](../../../../engine/core/asset/bmfont-asset.cpp) 和 [BMFontManager](../../../../engine/core/font/bmfont-manager.cpp) 为依据；其他版本需重新核对：

- 文本与 XML 有解析入口，不能因此推断支持 BMFont 二进制或其他工具的工程文件。文本解析使用固定顺序的 `sscanf`，应保留示例中的字段顺序。
- 当前渲染取得第 0 页纹理，不能仅因描述里存在 `page` 字段就启用多页。默认导出 `pages=1`、所有 `page=0`。
- 半角空格的行宽统计固定使用生成字号的 1/3；绘制循环却先检查字形是否存在。完全省略 id=32 可能出现“统计了空格宽，但后续字未推进”的差异，因此应显式输出 id=32 的零尺寸条目。其 `xadvance` 仍不能改变当前引擎的半角空格规则。全角空格可用 id=12288、零尺寸和明确步进。
- 当前排版未按 `base` 重新调整字形，也未应用 kerning 对；需要正确的 `yoffset` 和逐字步进，不能只改 base 期待画面移动。
- 当前文本解析按 `char` 前缀匹配，`chars count=...` 也会进入逐字分支且未检查转换结果。生成端应独立校验条目；Boo 接入时需检查解析结果，此解析器问题不应通过给通用文件删除标准计数字段来掩盖。

这些是运行时兼容注意事项，不应推广为 BMFont 格式本身的限制。
