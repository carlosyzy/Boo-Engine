# UITrail

头文件 `core/renderer/ui/ui-trail.h`，注册名 `UITrail`，挂载 Node2D。组件构造创建私有默认材质/动态网格，默认共享白贴图。

- 采样使用世界/设计坐标，不乘节点尺寸或缩放。
- 宽度默认 10、生命周期 1 秒，默认未播放；宽度/生命周期钳制到非负。
- 先配置 `setWidth(int)`、`setLifeTime(float)`、`setColor`，再 `play()`，逐帧移动节点形成轨迹；一次性移动不会形成持续轨迹。
- `stop()` 立即清空历史；`OnDisable` 会 `stop`，重新启用后需要重新 `play`。
- 纹理支持 `setTexture` / `setTextureAsync`，图集支持 `setAtlasFrame` / `setAtlasFrameAsync`，参数与 UISprite 同类，当前只支持第一张图集纹理。

调用代码见 [Renderer 输入示例](../examples/input.md)。完整声明见 [ui-trail.h](../../../../engine/core/renderer/ui/ui-trail.h)，实现见 [ui-trail.cpp](../../../../engine/core/renderer/ui/ui-trail.cpp)。
