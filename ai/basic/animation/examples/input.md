# 同步加载 GLB 后播放已知片段

```cpp
#include "core/animation/animation.h"
#include "core/components/3d/glb-model.h"
#include "core/scene/node-3d.h"

bool playModel(Boo::Node3D* host, const std::string& path,
               const std::string& clipName) {
    auto* model = dynamic_cast<Boo::GLBModel*>(host->addComponent("GLBModel"));
    if (!model) return false;
    model->setGLB(path);
    auto* player = dynamic_cast<Boo::Animation*>(host->getComponent("Animation"));
    if (!player) return false;
    player->setWrapMode(Boo::EAnimationWrapMode::Loop);
    return player->play(clipName);
}
```

host 应已挂到打开场景的 root3D，场景需要有效 3D Camera。path 和 clipName 由实际资源提供。
