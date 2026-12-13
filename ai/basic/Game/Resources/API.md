# Game API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## game.h

[common/engine/core/game.h](../../../../engine/core/game.h)

```cpp
std::string getName();
Game();
~Game();
void init(Windows *platform, InitConfig &config);
void init(MacOS *platform, InitConfig &config);
void init(Android *platform, InitConfig &config);
void init(HarmonyOS *platform, InitConfig &config);
void init(Linux *platform, InitConfig &config);
Windows *getWindows();
MacOS *getMacOS();
Android *getAndroid();
HarmonyOS *getHarmonyOS();
Linux *getLinux();
void setFrameRate(int frameRate);
const int getFrameRate() const;
const int getFps() const;
Scene *getScene();
void openScene(Scene *scene);
void resize(int logicalWidth, int logicalHeight, int physicalWidth, int physicalHeight);
bool getIsClose();
void start();
void stop();
void close();
void tick();
void addCompClearCaches(Component *comp);
void addNodeClearCaches(Node *node);
void updateMouseState(int button, int action, int mods);
void updateMousePos(double xpos, double ypos);
void updateKeyState(int key, int scancode, int action, int mods);
void updateScroll(double xoffset, double yoffset);
void updateTouch(int action, float x, float y);
```

## scheduler-manager.h

[common/engine/core/scheduler/scheduler-manager.h](../../../../engine/core/scheduler/scheduler-manager.h)

```cpp
SchedulerManager();
~SchedulerManager();
void init();
int schedule(std::function<void()> callBack, float interval);
int scheduleOnce(std::function<void()> callBack, float interval);
void unschedule(int scheduleID);
void update(float dt);
```
