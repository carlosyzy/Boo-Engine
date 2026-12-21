# 图集制作输出示例

## 产物

- `ui.png`：打包后的图集纹理。
- `ui.atlas`：Boo Engine 图集描述，字段见 [格式与兼容性](../resources/format.md)。

```json
{
 "name": "Boo Engine",
 "image": "ui.png",
 "size": { "w": 128, "h": 128 },
 "frames": {
  "icon.png": {
   "frame": { "x": 2, "y": 2, "w": 20, "h": 24, "rotated": false },
   "sourceColor": { "x": 6, "y": 4, "w": 20, "h": 24 },
   "sourceSize": { "w": 32, "h": 32 }
  }
 }
}
```

## 交付说明

- 可复现的命令或配置文件、产物位置。
- 输入清单与排除清单、帧数与尺寸。
- 兼容性与预览检查结果；无法运行打包器或目标运行时的检查，明确标记未验证。

## 运行时接入

打包完成不代表运行时已使用图集，加载与引用方式见 [Renderer](../../../basic/renderer/SKILL.md) 和 [Asset](../../../basic/asset/SKILL.md)。
