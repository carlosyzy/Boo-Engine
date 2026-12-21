# Animation 节点与骨骼动画

核对日期：2026-12-20。源码：`engine/core/animation/animation.h`、`animation.cpp`。

Animation 是节点变换播放器，通过 AnimationAsset 的通道路径绑定节点；蒙皮骨骼同样是节点，由 SkinnedMeshRenderer 将姿态转换为蒙皮矩阵。不要把播放器当作渲染器。

## 播放控制

- `bool addClip(const std::string &name, AnimationAsset *asset)`：注册有效片段，检查返回值。
- `bool play(const std::string &name)`：按注册名称播放，检查返回值。
- `pause()` / `resume()`：暂停与继续。
- `stop()`：停止并归零播放时间，保留当前显示姿态；`resetPose()` 才恢复绑定时的基础变换。
- `bool setTime(double time)`：以秒定位，限制到 `[0, getDuration()]`，立即应用姿态。
- `setSpeed(float speed)`：有限浮点播放倍率，允许负数反向播放。
- `setWrapMode(EAnimationWrapMode mode)`：Once、Loop、PingPong、ClampForever，默认 Loop。
- `getState()`、`isPlaying()`、`getTime()`、`getDuration()`、`getCurrentClip()`：查询状态。
- `getClip(name)` / `removeClip(name)`：查询与移除片段。

## 绑定与约束

`setBindingRoot(Node*)` 指定查找入口，默认是组件宿主；通道 path 按节点层级解析。修改层级后调用 `rebind()`。位置、四元数旋转和缩放支持 LINEAR、STEP、CUBICSPLINE；当前 addClip 拒绝带 morph weight 时间序列的片段。不要宣称支持动画混合、状态机或 morph 动画。

GLBModel 加载后按 GLB 片段名注册 Animation，不自动播放。无名片段使用 `Animation <索引>`，重名追加 ` (1)` 等后缀。同步加载后可取宿主上的 Animation；异步加载必须等模型实际创建完成。不要凭空假设模型有 Idle 或 Walk。

AnimationManager 由引擎管理更新，业务不应再手动推进同一播放器。

[Animation 声明](../../../../engine/core/animation/animation.h) · [实现](../../../../engine/core/animation/animation.cpp)
