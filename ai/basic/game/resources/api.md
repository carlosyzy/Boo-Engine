# Game API

以下声明摘自当前源码；完整类型定义及继承方法以所链接头文件为准。

## game.h

[engine/core/game.h](../../../../engine/core/game.h)

```cpp
void post(std::function<void(Game&)> job);
std::string getName();
Game(std::string projectName);
~Game();
void init(Windows *platform);
void init(MacOS *platform);
void init(Android *platform);
void init(HarmonyOS *platform);
void init(Linux *platform);
void setFrameRate(int frameRate);
const int getFrameRate();
const int getFps();
Scene *getScene();
void openScene(Scene *scene);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void setVKSurfaceKHR(VkSurfaceKHR surface,int logicalWidth, int logicalHeight, int physicalWidth, int physicalHeight);
void destroyVKSurfaceKHR();
Windows *getWindows();
MacOS *getMacOS();
Android *getAndroid();
HarmonyOS *getHarmonyOS();
Linux *getLinux();
void resize(int logicalWidth, int logicalHeight, int physicalWidth, int physicalHeight);
void start();
void stop();
void close();
void loop();
void addCompClearCaches(Component *comp);
void addNodeClearCaches(Node *node);
void updateMouseState(int button, int action, int mods);
void updateMousePos(double xpos, double ypos);
void updateKeyState(int key, int scancode, int action, int mods);
void updateScroll(double xoffset, double yoffset);
void updateTouch(int action, float x, float y);
void windowMinify();
void windowRestore();
```
