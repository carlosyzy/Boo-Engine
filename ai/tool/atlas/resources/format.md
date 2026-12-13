# 图集字段与 Boo Engine 兼容性

## TexturePacker 中间数据

使用 JSON Hash，顶层 `frames` 是以帧名为键的对象，`meta` 提供 `image` 和 `size`。

| 中间字段 | 含义 | 转换后语义 |
|---|---|---|
| `meta.image` | PNG 路径 | 最终描述中的 `image`，发布时应规范为相对路径 |
| `meta.size` | 图集宽高 | `size` |
| `frames[name].frame` | 图集内矩形 | `frame` |
| `rotated` | 是否旋转 | 保持 false，并校验输入，不应把 true 强行改成 false |
| `spriteSourceSize` | 裁剪区域在原图中的位置及大小 | 原图有效区域，字段名取决于消费者版本 |
| `sourceSize` | 未裁剪画布大小 | `sourceSize` |

缺少必需字段或宽高非法应报错，不能静默填 0 后宣称转换成功。禁旋转流程不需要另算中心 `offset`；它不能替代原图有效区域字段。

## 字段版本差异：接入前必须核对

历史导出约定以 `sourceColorRect` 保存有效区域，`rotated` 位于帧条目顶层。当前仓库的 [AtlasAsset](../../../../engine/core/asset/atlas-asset.cpp) 实际读取的是 `data["sourceColor"]`，旋转标记则从 `data["frame"]["rotated"]` 读取。两者不能直接视为同一契约。

面向此实现，禁旋转单页描述可写为：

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

若目标版本读取 `sourceColorRect` 与条目顶层 `rotated`，转换器需改用对应字段。需要同时兼容多个版本时可显式导出两组相同语义的字段，但必须分别验收；不要根据扩展名推断格式一致，也不要仅因解析未报错就认为裁剪正确。

`name="Boo Engine"` 和 1 空格 JSON 缩进是导出约定；裁剪位置、原图大小、帧矩形与纹理路径才是恢复图像所需的数据。目标运行时若有其他格式契约，应按其要求导出。

## 坐标关系

以上例为例：源图为 32×32，非透明区从 `(6,4)` 开始，尺寸 20×24；打包后在图集 `(2,2)`。运行时取图集矩形作为 UV，再依据原图中的 `(6,4)` 和 32×32 画布恢复排版。丢失裁剪位置会造成锚点偏移，丢失原图尺寸会改变布局。

当前格式顶层只有一张 `image`；单页能力不能推导为多页支持。Boo 的图集加载 API 见 [Asset](../../../basic/asset/SKILL.md)，精灵使用见 [Renderer](../../../basic/renderer/SKILL.md)。
