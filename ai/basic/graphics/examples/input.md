# Graphics 输入示例

## 材质

片段在引擎启动后执行。

```cpp
#include "boo.h"
#include "core/asset/material-asset.h"
#include "core/renderer/ui/ui-sprite.h"

auto* material = dynamic_cast<Boo::MaterialAsset*>(
    Boo::assetManager->getAsset("materials/example.mtl", true));
if (material && sprite) {
    material->setProperty("tint", 1.0f, 0.8f, 0.5f, 1.0f);
    material->setTexture("mainTexture", "textures/example.png");
    sprite->setMaterial(material);
}
```

内置材质直接通过常量引用，不需要加载文件：

```cpp
sprite->setMaterial(Boo::AssetBuiltinMaterial::UI);
```

`.mtl` 文件内容参考 [ui.mtl.json](../templates/ui.mtl.json)。

## 着色器

### 材质声明

`materials/blink.mtl`，使用内置顶点着色器和自定义片元着色器：

```json
{
  "layer": 0,
  "type": 1,
  "vert": "builtin::ui.vert",
  "frag": "shaders/blink.frag.spv",
  "properties": [
    { "name": "uTime",  "type": "float", "value": 0.0 },
    { "name": "uSpeed", "type": "float", "value": 1.0 },
    { "name": "uTint",  "type": "vec4",  "value": [1.0, 1.0, 1.0, 1.0] }
  ],
  "textures": [
    { "name": "mainTexture", "path": "textures/example.png" }
  ]
}
```

### 片元着色器

`shaders/blink.frag`，完整文件见 [blink.frag](../templates/blink.frag)：

```glsl
#version 450
layout(location = 0) in vec2 uv;
layout(location = 1) in vec4 color;
layout(set = 0, binding = 1) uniform sampler2D baseTexture;
layout(location = 0) out vec4 outColor;
layout(std430, push_constant) uniform PushConstants {
    float uTime;
    float uSpeed;
    float uTintR;
    float uTintG;
    float uTintB;
    float uTintA;
} pc;

void main() {
    vec4 tex = texture(baseTexture, uv);
    float blink = 0.5 + 0.5 * sin(pc.uTime * pc.uSpeed);
    vec4 tint = vec4(pc.uTintR, pc.uTintG, pc.uTintB, pc.uTintA);
    outColor = tex * color * tint;
    outColor.a *= blink;
}
```

### 编译

```sh
glslang -V -S frag shaders/blink.frag -o shaders/blink.frag.spv
```

### 运行时更新属性

```cpp
#include "boo.h"
#include "core/asset/material-asset.h"

// material 为加载 materials/blink.mtl 得到的 MaterialAsset*
material->setProperty("uTime", elapsed);
material->setProperty("uTint", 1.0f, 0.5f, 0.5f, 1.0f);
```
