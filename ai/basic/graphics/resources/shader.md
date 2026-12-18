# 着色器

引擎只加载预编译的 SPIR-V：GLSL 源码在开发期编译为 `.spv`，运行时由 `ShaderAsset` 加载，再通过材质的 `vert` / `frag` 引用。着色器分顶点（Vertex）与片元（Fragment）两个阶段，接口见 [ShaderAsset](../../asset/resources/shader-asset.md)。

## 编写约定

- `#version 450`；`.vert` 用 `-S vert` 编译，`.frag` 用 `-S frag` 编译。
- 顶点输入、Uniform 缓冲和纹理槽使用固定布局，见下方内置着色器。
- 片元着色器用 `layout(set = 0, binding = 1)` 采样第一个纹理槽，输出写到 `layout(location = 0) out vec4`。
- 材质属性通过 push constant 传入，只能写在片元着色器中，接收块的声明顺序必须与材质 `properties` 一致，见下方 Push Constant。

## 编译

使用 [GLSL to SPV](../../../tool/glsl-to-spv/SKILL.md) 随附的 glslang：

```sh
glslang -V -S frag shaders/blink.frag -o shaders/blink.frag.spv
```

产物随资源发布，在材质 `.mtl` 的 `vert` / `frag` 字段填写路径。

## 内置着色器

| 着色器 | 顶点 | 片元 | 配套材质 | 使用组件 |
|---|---|---|---|---|
| UI | `builtin::ui.vert` | `builtin::ui.frag` | `builtin::ui.mtl` | UISprite、UIBMFontText、UIParticle 等 |
| 遮罩 | `builtin::ui-mask.vert` | `builtin::ui-mask.frag` | `builtin::ui-mask-add.mtl`、`builtin::ui-mask-sub.mtl` | UIMask |
| 拖尾 | `builtin::ui-trail.vert` | `builtin::ui-trail.frag` | `builtin::ui-trail.mtl` | UITrail |

### 顶点输入布局

三套着色器共用同一套顶点输入。location 0、1 来自网格顶点缓冲，其余来自每个 UI 实例一份的实例数据，由材质填充。

| location | 名称 | 类型 | 来源 |
|---|---|---|---|
| 0 | `l_position` | vec3 | 顶点位置 |
| 1 | `l_texCoord` | vec2 | 顶点 UV |
| 2 ~ 5 | `w_matrix` | mat4 | 世界矩阵，对应 `setModelWorldMatrix()` |
| 6 | `in_color` | vec4 | 颜色与透明度，对应 `setUIColor()` |
| 7 | `l_atlasSourceRect` | vec4 | 图集采样区域，对应 `setUIAtlasFrame()` 前四个参数 |
| 8 | `l_atlasColorRect` | vec4 | 图集裁剪边界，对应 `setUIAtlasFrame()` 后四个参数 |

### Uniform 与纹理

顶点着色器的 Uniform 缓冲：

```glsl
layout(set = 0, binding = 0) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    float time;
} ubo;
```

片元着色器的纹理采样器位于 set 0，binding 1 ~ 10 对应材质的 10 个纹理槽；binding 1 是第一个纹理槽 `mainTexture`。

### 顶点着色器 `builtin::ui.vert`

```glsl
#version 450
layout(location = 0) in vec3 l_position;
layout(location = 1) in vec2 l_texCoord;
layout(location = 2) in mat4 w_matrix;
layout(location = 6) in vec4 in_color;
layout(location = 7) in vec4 l_atlasSourceRect;
layout(location = 8) in vec4 l_atlasColorRect;
layout(set = 0, binding = 0) uniform UniformBufferObject {
    mat4 view;
    mat4 proj;
    float time;
} ubo;
layout(location = 0) out vec2 uv;
layout(location = 1) out vec4 color;
layout(location = 2) out vec4 atlasSourceRect;
layout(location = 3) out vec4 atlasColorRect;
void main() {
    vec4 worldPos = w_matrix * vec4(l_position, 1.0);
    vec4 viewPos  = ubo.view * worldPos;
    gl_Position = ubo.proj * viewPos;
    uv = l_texCoord;
    atlasSourceRect = l_atlasSourceRect;
    atlasColorRect = l_atlasColorRect;
    color = in_color;
}
```

### 片元着色器 `builtin::ui.frag`

```glsl
#version 450
layout(location = 0) in vec2 uv;
layout(location = 1) in vec4 color;
layout(location = 2) in vec4 atlasSourceRect;
layout(location = 3) in vec4 atlasColorRect;
layout(set = 0, binding = 1) uniform sampler2D baseTexture;
layout(location = 0) out vec4 outColor;
vec4 textureSampleUI() {
    // 把网格 UV 映射到图集中对应的子图区域
    vec2 sourceUV = atlasSourceRect.xy + uv * atlasSourceRect.zw;
    vec2 colorStart = atlasColorRect.xy;
    vec2 colorEnd = colorStart + atlasColorRect.zw;
    // 超出有效范围的片元返回透明
    bool outside = any(lessThan(sourceUV, colorStart)) || any(greaterThan(sourceUV, colorEnd));
    if (outside) {
        return vec4(0.0);
    }
    return texture(baseTexture, sourceUV);
}
void main() {
    vec4 baseColor = vec4(1.0) * color;
    vec4 textureColor = textureSampleUI();
    outColor = baseColor * textureColor;
}
```

- `atlasSourceRect`：xy 为子图在图集中的起点，zw 为子图尺寸；`sourceUV = 起点 + uv × 尺寸`。
- `atlasColorRect`：xy 为边界起点，zw 为边界尺寸，`sourceUV` 超出范围的片元输出全透明，用于切掉子图边缘的相邻像素。
- 材质初始化时调用 `setUIAtlasFrame(0, 0, 1, 1, 0, 0, 1, 1)`，此时 `sourceUV = uv`。
- 最终颜色为 `color × 采样颜色`，`color` 的透明度直接参与相乘。

以上 GLSL 按内置 SPIR-V 的逻辑还原，变量名与 SPIR-V 中一致。

## Push Constant（着色器侧）

材质属性的声明方式见 [材质](material.md)。接收块的成员与材质属性按声明顺序对应，与名字无关。

```glsl
layout(std430, push_constant) uniform PushConstants {
    float uTime;     // 第 1 个属性，偏移 0
    float uSpeed;    // 第 2 个属性，偏移 4
    float uTintR;    // 第 3 个属性（vec4）的第 1 个分量，偏移 8
    float uTintG;    // 偏移 12
    float uTintB;    // 偏移 16
    float uTintA;    // 偏移 20
} pc;
```

属性偏移等于前面所有属性的字节数之和，示例总大小为 24 字节。

### 布局变化

属性的数量和类型顺序是管线标识的一部分，增删属性或调换顺序后，着色器接收块必须同步修改。材质没有声明属性时，引擎不推送 push constant。

带 push constant 的完整片元着色器见 [blink.frag](../templates/blink.frag)。
