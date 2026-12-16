#version 450
layout(location = 0) in vec2 uv;
layout(location = 1) in vec4 color;
layout(set = 0, binding = 1) uniform sampler2D baseTexture;
layout(location = 0) out vec4 outColor;
layout(std430, push_constant) uniform PushConstants {
    float uTime;     // 第 1 个属性，偏移 0
    float uSpeed;    // 第 2 个属性，偏移 4
    float uTintR;    // 第 3 个属性（vec4）的第 1 个分量，偏移 8
    float uTintG;    // 偏移 12
    float uTintB;    // 偏移 16
    float uTintA;    // 偏移 20
} pc;

void main() {
    vec4 tex = texture(baseTexture, uv);
    float blink = 0.5 + 0.5 * sin(pc.uTime * pc.uSpeed);
    vec4 tint = vec4(pc.uTintR, pc.uTintG, pc.uTintB, pc.uTintA);
    outColor = tex * color * tint;
    outColor.a *= blink;
}
