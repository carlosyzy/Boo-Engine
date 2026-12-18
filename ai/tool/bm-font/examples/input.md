# 位图字体制作输入示例

## 调用项目提供

| 项目 | 说明 |
|---|---|
| 字体渲染模式 | TTF/OTF 路径、字符集、字号与输出名 |
| 图片导入模式 | “Unicode 字符 → 图片”映射及每字基线、偏移、步进 |
| 文本范围 | 界面文案、本地化文件、配置、动态数字与格式符号 |
| 可复现配置 | 输入字体与版本、字符集、生成尺寸、cell/行高/基线、间距、纹理上限、输出目录、样张 |
| 字体授权 | 从字体作者或正式发布渠道取得，并保存许可证 |

## 可见字符映射示例

每行“一个字符 + 半角空格 + ASCII 文件名”：

```text
0 0.png
A up_A.png
a low_a.png
# hash.png
水 shui.png
术 shu.png
树 shu2.png
% percent.png
```

## 缺字检查

```python
from fontTools import TTFont
cmap = TTFont(font_path).getBestCmap()
missing = [ch for ch in charset if ord(ch) not in cmap]
```
