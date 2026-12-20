---
name: animation
description: 使用 Boo Animation 播放节点变换及 GLB 骨骼动画，控制片段、时间、速度、循环与绑定。
---

# Animation

从 [API 与行为](resources/api.md) 核对播放控制。GLB 模型先按 [GLBModel](../components/resources/glb-model.md) 创建，再从宿主取 Animation；蒙皮见 [SkinnedMeshRenderer](../renderer/resources/skinned-mesh-renderer.md)。

- 使用 addComponent("Animation") 或 GLBModel 自动注册的播放器，不继承 Animation。
- 片段名来自实际资源，检查 addClip/play/setTime 的返回值。
- stop 保留姿态；恢复基础变换使用 resetPose。
- 支持 TRS 动画；不支持 morph 权重、混合树或动画状态机。

[输入示例](examples/input.md) · [预期结果](examples/output.md) · [易错点](resources/pitfalls.md)
