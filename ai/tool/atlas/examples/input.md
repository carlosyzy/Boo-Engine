# 图集制作输入示例

## 调用项目提供

| 项目 | 说明 |
|---|---|
| 输入目录与文件清单 | 是否递归扫描；只纳入支持的源图片，帧名必须唯一 |
| 帧名规则 | 保留扩展名或相对目录，由调用方约定 |
| 输出目录与名称 | 如 `output/ui.png`、`output/ui.atlas`，与输入隔离 |
| 排除清单 | 大底图、需独立加载的图片、旧图集、预览图 |
| 目标运行时 | 确定描述格式、裁剪/旋转、多页支持及采样方式 |
| 尺寸限制 | 目标设备纹理限制与内存预算 |

## 起始配置

| 项目 | 起始值 | 调整条件 |
|---|---|---|
| 算法 | MaxRects | — |
| 旋转 | 禁用 | Boo 运行时未实现旋转还原 |
| 裁剪 | Trim | 保留原图尺寸及裁剪位置 |
| 帧间隔 | 2px | 有 mipmap 或较强缩放时另验边缘扩展 |
| 最大尺寸 | 1024×1024 | 超限拆组或独立加载 |
| 尺寸约束 | AnySize | 目标平台需要 POT 时改用相应约束 |
| 页数 | 单页 | 先核实消费者是否支持多页 |

## 命令示例

```sh
TexturePacker --format json --algorithm MaxRects --disable-rotation --trim-mode Trim \
  --shape-padding 2 --max-width 1024 --max-height 1024 \
  --sheet output/ui.png --data output/ui.json input/
```

具体参数写法以所用版本帮助为准；TexturePacker JSON Hash 只是中间数据，需再按 [格式契约](../resources/format.md) 转换为 Boo Engine 描述。
