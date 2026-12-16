# 材质

材质把着色器、纹理、属性和渲染状态组织为一个可复用资源，由 `MaterialAsset` 承载，头文件 `core/asset/material-asset.h`。渲染组件（如 UISprite）引用材质完成绘制，多个组件可以共享同一份材质与纹理。

## 接口

```cpp
MaterialAsset(AssetManager *manager);
MaterialAsset(AssetManager *manager, std::string path, std::string name);
void create(const json &materialData);
void create(MaterialAsset *mtl);
void sync(MaterialAsset *mtl);
const json &getOriginData();
void setRenderType(ERendererType renderType);
void setVertexShader(ShaderAsset *vertex);
void setFragmentShader(ShaderAsset *fragment);
void setVertexShader(const std::string &vert);
void setFragmentShader(const std::string &frag);
void setModelWorldMatrix(const std::array<float, 16> &modelMatrix);
void setModelWorldMatrixIT(const std::array<float, 16> &modelMatrixIT);
void setUIColor(float r, float g, float b, float w);
void setUIAtlasFrame(float &sourceX, float &sourceY, float &sourceWidth, float &sourceHeight, float &colorX, float &colorY, float &colorWidth, float &colorHeight);
void setTexture(const std::string &texturePath);
void setTexture(TextureAsset *texture);
void setTexture(const std::string &name, const std::string &path);
void setTexture(const std::string &name, TextureAsset *texture);
const std::vector<TextureAsset *> &getTextures();
void setRenderTexture(BooGfx::GfxRenderTexture *renderTexture);
void setRenderTexture(const std::string &name, BooGfx::GfxRenderTexture *renderTexture);
void setProperty(const std::string &name, const std::string &type, const json &value);
void setProperty(const std::string &name, int value);
void setProperty(const std::string &name, float value);
void setProperty(const std::string &name, float x, float y);
void setProperty(const std::string &name, float x, float y, float z);
void setProperty(const std::string &name, float x, float y, float z, float w);
void setCullMode(ERendererCullMode cullMode);
BooGfx::GfxMaterial *getGfxMaterial();
virtual void destroy() override;
~MaterialAsset() {}
```

## .mtl 字段

材质 `.mtl` 是 JSON 文件，通过 `Boo::assetManager->getAsset(path, true)` 取得 `MaterialAsset*`，再交给渲染组件的 `setMaterial`。

| 字段 | 说明 |
|---|---|
| layer | 渲染层：None=-1，UI=0，Model=1 |
| type | 渲染类型：None=-1，Opaque=0，Transparent=1 |
| vert / frag | 顶点 / 片元着色器资源路径，`builtin::` 前缀为引擎内置着色器 |
| polygonMode | Fill=0 填充，Line=1 线框 |
| cullMode | None=0，Front=1，Back=2 |
| depthTest / depthWrite | 深度测试 / 写入开关，0=关，1=开 |
| depthCompareOp | Never=0，Less=1，LessOrEqual=2，Greater=3，GreaterOrEqual=4，Equal=5，NotEqual=6，Always=7 |
| stencilTest | 模板测试开关，0=关，1=开 |
| stencilFront/BackCompareOp | 模板比较操作，取值同 depthCompareOp |
| stencilFront/BackFailOp、DepthFailOp、PassOp | Keep=0，Increment_Add=3，Decrement_Subtract=4，Replace=5 |
| colorBlend | 颜色混合开关，0=关，1=开 |
| srcColorBlendFactor / dstColorBlendFactor | One=0，Zero=1，SrcColor=2，DstColor=3，SrcAlpha=4，DstAlpha=5，OneMinusSrcAlpha=6，OneMinusDstAlpha=7 |
| colorBlendOp / alphaBlendOp | Add=0，Subtract=1 |
| srcAlphaBlendFactor / dstAlphaBlendFactor | 取值同颜色混合因子 |
| properties | 着色器属性数组，每项含 name、type、value |
| textures | 纹理槽数组，每项含 name、path |

完整示例见 [ui.mtl.json](../templates/ui.mtl.json)。

## 内置材质

内置材质以预编译形式保存在 `engine/core/asset/builtin/`，通过 `builtin::` 路径引用，常量定义在 `core/asset/asset-manager.h`。

| 常量 | 路径 | 着色器 | 用途 |
|---|---|---|---|
| `AssetBuiltinMaterial::UI` | `builtin::ui.mtl` | `builtin::ui.vert` / `builtin::ui.frag` | UISprite、UIBMFontText、UIParticle 等普通 UI |
| `AssetBuiltinMaterial::UIMaskAdd` | `builtin::ui-mask-add.mtl` | `builtin::ui-mask.vert` / `builtin::ui-mask.frag` | UIMask，常规渲染阶段 |
| `AssetBuiltinMaterial::UIMaskSub` | `builtin::ui-mask-sub.mtl` | 同上 | UIMask，后置渲染阶段 |
| `AssetBuiltinMaterial::UITrail` | `builtin::ui-trail.mtl` | `builtin::ui-trail.vert` / `builtin::ui-trail.frag` | UITrail |
| `AssetBuiltinMaterial::Unlit` | `builtin::unlit.mtl` | `builtin::unlit.vert` / `builtin::unlit.frag` | 无光照 |

### UI 材质

开启模板测试（比较 Equal=5）和颜色混合（SrcAlpha=4 / OneMinusSrcAlpha=6），与遮罩材质配合实现裁剪。完整字段见 [ui.mtl.json](../templates/ui.mtl.json)。

### 遮罩材质

UIMask 用一对材质实现裁剪，两者除模板通过操作外字段相同，均不采样纹理：

- Add 材质：模板通过操作为 Increment_Add=3，在常规渲染阶段把遮罩区域的模板值加 1。
- Sub 材质：模板通过操作为 Decrement_Subtract=4，在后置渲染阶段把模板值减 1，恢复现场。

工作原理：

1. 引擎每帧把模板参考值归零。
2. UIMask 在常规渲染阶段用 Add 材质绘制遮罩形状，遮罩区域内模板值加 1，同时 StencilRef 加 1。
3. 后续 UI 组件用 UI 材质绘制，模板比较为 Equal，只在模板值等于参考值的区域显示，即遮罩范围内。
4. UIMask 在后置渲染阶段用 Sub 材质再画一次，模板值减 1，不影响遮罩外的后续渲染。
5. 多个遮罩嵌套时参考值逐层累加，形成层级交集。

## Push Constant（材质侧）

材质通过 `properties` 声明的属性，在每次绘制时通过 push constant 整块推送给片元着色器，适合时间、速度、染色这类每个材质各自不同的少量数据。着色器一侧如何接收见 [着色器](shader.md)。

```json
"properties": [
    { "name": "uTime",  "type": "float", "value": 0.0 },
    { "name": "uSpeed", "type": "float", "value": 1.0 },
    { "name": "uTint",  "type": "vec4",  "value": [1.0, 1.0, 1.0, 1.0] }
]
```

| type | value 写法 | 字节数 | setProperty 调用 |
|---|---|---|---|
| int | 整数，如 `1` | 4 | `setProperty(name, 整数)` |
| float | 小数，如 `1.0` | 4 | `setProperty(name, 小数)` |
| vec2 | `[x, y]` | 8 | `setProperty(name, x, y)` |
| vec3 | `[x, y, z]` | 12 | `setProperty(name, x, y, z)` |
| vec4 | `[x, y, z, w]` | 16 | `setProperty(name, x, y, z, w)` |

- 属性按数组顺序紧密排列，不做对齐填充；偏移等于前面所有属性的字节数之和。
- 属性的数量和类型顺序是管线标识的一部分，增删属性或调换顺序后，着色器接收块必须同步修改。
- `setProperty` 只能修改已声明的属性，名称或值类型与声明不一致时不生效，修改在下一次绘制时生效。
- 材质没有声明属性时，引擎不推送 push constant。单个材质的属性总大小建议不超过 128 字节。
