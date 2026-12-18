# Boo API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## boo.h

[boo.h](../../../../engine/boo.h)

```cpp
extern Game *game;
extern Event *event;
extern Screen *screen;
extern AssetManager *assetManager;
extern Input *input;
extern AudioManager *audioManager;
extern SchedulerManager *schedulerManager;
extern Profiler *profiler;
```

## 公共枚举

UIDesignFitMode定义在core/game.h：None/Width/Height/Full。
EComponentLayer为Default/Layer2D/Layer3D；ENodeLayer为Default/Node2D/Node3D/Scene。
ENodeGroup为位掩码：Default=1<<0、Node3D=1<<1、Node2D=1<<2。
