#include "game.h"
#include "boo.h"
#include "log.h"
// 引擎初始化模块
#include "core/builtin/object-datas.h"
#include "core/builtin/object-destory.h"
#include "core/event/event.h"
#include "core/input/input.h"
#include "core/scheduler/scheduler-manager.h"
// 平台模块
#include "core/platforms/android/android.h"
#include "core/platforms/harmonyos/harmonyos.h"
#include "core/platforms/linux/linux.h"
#include "core/platforms/macos/macos.h"
#include "core/platforms/windows/windows.h"

// 图形模块
#include "core/gfx/gfx-manager.h"
// 资产模块
#include "core/asset/asset-manager.h"
#include "core/asset/file-loader.h"
// 工具模块
#include "core/util/json-util.h"
#include "core/util/local-util.h"
#include "core/util/time-util.h"

// 渲染模块
#include "core/alpha/alpha.h"
#include "core/component/component.h"
#include "core/renderer/renderer-mgr.h"
#include "core/scene/node.h"

namespace Boo {

Game::Game(std::string projectName)
    : _deltaTime(0), _frameRate(30), _alphaTime(0.3), _name(projectName),
      _curScene(nullptr), _windows(nullptr), _macos(nullptr), _android(nullptr),
      _harmonyos(nullptr), _isClose(false), _isRunning(false),
      _isStarted(false) {
    ObjectDatas::init();
    this->_objectDestory = new ObjectDestory();
    LOGI("[Boo:Game]::Initialize event system");
    event = new Event();
    LOGI("[Boo:Game]::Initialize input system");
    input = new Input();
    LOGI("[Boo:Game]::Initialize scheduler manager");
    schedulerManager = new SchedulerManager();
}
void Game::init(Windows *platform) {
#if defined(BOO_PLATFORM_WINDOWS)
    LOGI("[Boo:Game]::Initialize window");
    this->_windows = platform;

    LOGI("[Boo:Game]::Initialize Gfx");
    BooGfx::GfxManager::getInstance()->init(
        this->_windows->getGetInstanceProcAddr(),
        this->_windows->getVkInstance());

    LOGI("[Boo:Game]::Initialize asset manager");
    FileLoader *fileLoader = new FileLoader();
    fileLoader->setWindowAssetsPath(this->_windows->getAssetsRoot() + "/" +
                                    this->_name);
    assetManager = new AssetManager(fileLoader);
    LOGI("[Boo:Game]::Initialize audio manager");
    audioManager = new AudioManager();
    LOGI("[Boo:Game]::Initialize screen");
    screen = new Screen();
    // 初始化本地缓存目录
    LocalUtil::init(this->_windows->getLocalCacheRoot() + "/BooEngine/" +
                    this->_name);
    // 初始化设置
    this->_initSetting();
#endif
}
void Game::init(MacOS *platform) {
#if defined(BOO_PLATFORM_MACOS)
    LOGI("[Boo:Game]::Initialize macOS");
    this->_macos = platform;
    LOGI("[Boo:Game]::Initialize Gfx");
    BooGfx::GfxManager::getInstance()->init(
        this->_macos->getGetInstanceProcAddr(), this->_macos->getVkInstance());
    LOGI("[Boo:Game]::Initialize asset manager");
    FileLoader *fileLoader = new FileLoader();
    fileLoader->setWindowAssetsPath(this->_macos->getAssetsRoot() + "/" +
                                    this->_name);
    assetManager = new AssetManager(fileLoader);
    LOGI("[Boo:Game]::Initialize audio manager");
    audioManager = new AudioManager();
    LOGI("[Boo:Game]::Initialize screen");
    screen = new Screen();
    // 初始化本地缓存目录
    LocalUtil::init(this->_macos->getLocalCacheRoot() + "/BooEngine/" +
                    this->_name);
    // 初始化设置
    this->_initSetting();
#endif
}
void Game::init(Linux *platform) {
#if defined(BOO_PLATFORM_LINUX)
    this->_linux = platform;
    LOGI("[Boo:Game]::INIT LINUX");

    // // 初始化帧率
    // this->_frameRate = config.fps <= 0 ? 60 : config.fps;
    // this->_alphaTime = config.alphaTime <= 0 ? 0.3 : config.alphaTime;
    // // // 初始化设计尺寸
    // // int designWidth = config.designWidth <= 0 ? platform->getWidth() :
    // config.designWidth;
    // // int designHeight = config.designHeight <= 0 ? platform->getHeight() :
    // config.designHeight;
    // // // 初始化适配模式
    // // UIDesignFitMode fitMode = config.fitMode;
    // // view = new View(platform->getWidth(), platform->getHeight(), fitMode,
    // designWidth, designHeight); screen = new Screen();
    // screen->setDesignFitMode(config.fitMode);
    // screen->resizeLogical(platform->getLogicalWidth(),
    // platform->getLogicalHeight());
    // screen->resizePhysical(platform->getPhysicalWidth(),
    // platform->getPhysicalHeight()); screen->resizeDesign(config.designWidth,
    // config.designHeight); this->_initModules(); this->start();
#endif
}
void Game::init(Android *platform) {
#if defined(BOO_PLATFORM_ANDROID)
    LOGI("[Boo:Game]::Initialize Android");
    this->_android = platform;
    LOGI("[Boo:Game]::Initialize Gfx");
    BooGfx::GfxManager::getInstance()->init(
        this->_android->getGetInstanceProcAddr(),
        this->_android->getVkInstance());
    LOGI("[Boo:Game]::Initialize asset manager");
    FileLoader *fileLoader = new FileLoader();
    fileLoader->setAndroidAssetsManager(
        this->_name, this->_android->getAndroidAssetsManager());
    assetManager = new AssetManager(fileLoader);
    LOGI("[Boo:Game]::Initialize audio manager");
    audioManager = new AudioManager();
    LOGI("[Boo:Game]::Initialize screen");
    screen = new Screen();
    // 初始化本地缓存目录
    LocalUtil::init(this->_android->getLocalCacheRoot() + "/BooEngine/" +
                    this->_name);
    // 初始化设置
    this->_initSetting();
#endif
}
void Game::init(HarmonyOS *platform) {
#if defined(BOO_PLATFORM_HARMONYOS)
    LOGI("[Boo:Game]:INIT HARMONYOS");
    this->_harmonyos = platform;
    LOGI("[Boo:Game]::Initialize Gfx");
    BooGfx::GfxManager::getInstance()->init(
        this->_harmonyos->getGetInstanceProcAddr(),
        this->_harmonyos->getVkInstance());
    LOGI("[Boo:Game]::Initialize asset manager");
    FileLoader *fileLoader = new FileLoader();
    fileLoader->setNativeResourceManager(
        this->_name, this->_harmonyos->getOHResourceManager());
    assetManager = new AssetManager(fileLoader);
    LOGI("[Boo:Game]::Initialize audio manager");
    audioManager = new AudioManager();
    LOGI("[Boo:Game]::Initialize screen");
    screen = new Screen();
    // 初始化本地缓存目录
    LocalUtil::init(this->_harmonyos->getLocalCacheRoot() + "/BooEngine/" +
                    this->_name);
    // 初始化设置
    this->_initSetting();
#endif
}
void Game::_initSetting() {
    const json &setting = assetManager->getSetting();
    const std::string version =
        setting.contains("BooEngine") ? setting["BooEngine"] : "v1.0.0";
    const json &project =
        setting.contains("Project") ? setting["Project"] : json::object();
    int uiWidth =
        project.contains("uiWidth") ? project["uiWidth"].get<int>() : 100;
    int uiHeight =
        project.contains("uiHeight") ? project["uiHeight"].get<int>() : 100;
    int uiFitMode =
        project.contains("uiFitMode") ? project["uiFitMode"].get<int>() : 0;
    screen->resizeDesign(uiWidth, uiHeight);
    screen->setDesignFitMode((UIDesignFitMode)(uiFitMode));
    this->_frameRate = project.contains("fps") ? project["fps"].get<int>() : 60;
    if (this->_frameRate <= 0) {
        this->_frameRate = 60;
    } else if (this->_frameRate > 120) {
        this->_frameRate = 120;
    }

    this->_alphaTime =
        setting.contains("AlphaTime") ? setting["AlphaTime"].get<float>() : 0.3;
    if (this->_alphaTime <= 0)
        this->_alphaTime = 0.01;
}

void Game::setVKSurfaceKHR(VkSurfaceKHR surface,
                           int logicalWidth,
                           int logicalHeight,
                           int physicalWidth,
                           int physicalHeight) {
    BooGfx::GfxManager::getInstance()->setSurface(
        surface, physicalWidth, physicalHeight);
    screen->resizeLogical(logicalWidth, logicalHeight);
    screen->resizePhysical(physicalWidth, physicalHeight);
    RendererMgr::getInstance()->resize(physicalWidth, physicalHeight);
    this->start();
}
void Game::destroyVKSurfaceKHR() {
    this->stop();
    BooGfx::GfxManager::getInstance()->destroySurface();
}

void Game::_initRenderer() {
    LOGI("[Boo:Game]::Initialize renderer system");
    RendererMgr::getInstance()->init();
}

/**
 * @brief 初始化Alpha场景
 */
void Game::_initAlpha() {
    LOGI("[Boo:Game]::Initialize alpha splash screen");
    Alpha *alpha = new Alpha("AlphaScene");
    alpha->init(this->_alphaTime);
    this->openScene(alpha);
}
Windows *Game::getWindows() { return this->_windows; }
MacOS *Game::getMacOS() { return this->_macos; }
Android *Game::getAndroid() { return this->_android; }
HarmonyOS *Game::getHarmonyOS() { return this->_harmonyos; }
Linux *Game::getLinux() { return this->_linux; }
std::string Game::getName() { return this->_name; }

void Game::setFrameRate(int frameRate) { this->_frameRate = frameRate; }
const int Game::getFrameRate() { return this->_frameRate; }
const int Game::getFps() { return this->_fps; }
void Game::start() {
    LOGI("[Boo:Game]::start...");
    if (this->_isRunning)
        return;
    if (!this->_isStarted) {
        this->_initRenderer();
        this->_initAlpha();
        this->_isStarted = true;
    }
    this->_isRunning = true;
    this->_deltaTime = TimeUtil::nowTime();
}
void Game::stop() {
    LOGI("[Boo:Game]::stop...");
    if (!this->_isRunning)
        return;
    this->_isRunning = false;
}
void Game::close() {
    this->_isRunning = false;
    this->_isClose = true;
}
void Game::openScene(Scene *scene) {
    Scene *oldScene = this->_curScene;
    LOGI("[Boo:Game]::Open scene: %s", scene->getName().c_str());
    if (scene == nullptr) {
        return;
    }
    // 启动新场景
    this->_curScene = scene;
    this->_curScene->launch();
    // 销毁旧场景
    if (oldScene != nullptr) {
        oldScene->destroy();
        oldScene = nullptr;
    }
}
Scene *Game::getScene() { return this->_curScene; }
void Game::addCompClearCaches(Component *comp) {
    this->_objectDestory->addComponent(comp);
}
void Game::addNodeClearCaches(Node *node) {
    this->_objectDestory->addNode(node);
}

void Game::resize(int logicalWidth,
                  int logicalHeight,
                  int physicalWidth,
                  int physicalHeight) {
    // LOGI("[Boo:Game]::resize
    // width:%d,height:%d,physicalWidth:%d,physicalHeight:%d",logicalWidth,
    // logicalHeight,physicalWidth,physicalHeight);
    BooGfx::GfxManager::getInstance()->resize(physicalWidth, physicalHeight);
    screen->resizeLogical(logicalWidth, logicalHeight);
    screen->resizePhysical(physicalWidth, physicalHeight);
    RendererMgr::getInstance()->resize(physicalWidth, physicalHeight);
}
void Game::post(std::function<void(Game &)> job) {
    std::unique_lock lock(this->_queueMutex);
    if (this->_isClose) {
        return;
    }
    this->_jobs.push_back(std::move(job));
    this->_queueCv.notify_one();
}
void Game::loop() {
    for (;;) {
        std::deque<std::function<void(Game &)>> jobs;
        {
            std::unique_lock lock(this->_queueMutex);
            // if(!this->_isRunning){
            // 	//引擎非运行节点,强制10ms等待
            // std::this_thread::sleep_for(std::chrono::milliseconds(1));
            // }
            if (this->_isClose && this->_jobs.empty()) {
                break;
            }
            jobs.swap(this->_jobs);
        }
        for (auto job : jobs) {
            job(*this);
        }
        this->_tickMain();
    }
}

void Game::_tickMain() {
    long long deltaTime = TimeUtil::nowTime();
    if (!this->_isRunning) {
        return;
    }
    long long t = deltaTime - this->_deltaTime;
    if (t > (1000.0f / this->_frameRate)) {
        float dt = t / 1000.0f;
        this->_fps = static_cast<int>(std::ceil(1.0f / dt));
        this->_deltaTime = deltaTime;
        // LOGI("dt:%f", dt);
        this->_update(dt);
        this->_systemUpdate(dt); // 0.01
        this->_lateUpdate(dt);   // 0.02
        this->_renderUpdate(dt); // 0.05
        this->_clearUpdate(dt);
    }
}
void Game::_update(float &dt) {
    if (this->_curScene) {
        this->_curScene->update(dt);
    }
}
void Game::_systemUpdate(float &dt) {
    if (audioManager != nullptr) {
        audioManager->update(dt);
    }
    if (assetManager != nullptr) {
        assetManager->update(dt);
    }
    if (schedulerManager != nullptr) {
        schedulerManager->update(dt);
    }
}
void Game::_lateUpdate(float &dt) {
    if (this->_curScene) {
        this->_curScene->lateUpdate(dt);
    }
}
void Game::_renderUpdate(float &dt) {
    // 更新渲染器
    RendererMgr::getInstance()->render(this->_curScene); // 可以统计出渲染物体数量
    BooGfx::GfxManager::getInstance()->update(dt);
}
void Game::_clearUpdate(float &dt) {
    if (this->_objectDestory != nullptr) {
        this->_objectDestory->update(dt);
    }
    if (this->_curScene) {
        this->_curScene->clearNodeFrameFlag();
    }
    screen->clearFrameTransformFlag();
}
/**
 * @brief 鼠标按钮事件
 * @param button 鼠标按钮 0: 左键 1: 右键 2: 中键
 * @param action 事件动作 GLFW_PRESS(0): 按下 GLFW_RELEASE(1): 释放
 * @param mods 按键修饰符 GLFW_MOD_SHIFT: Shift GLFW_MOD_CTRL: Ctrl
 * GLFW_MOD_ALT: Alt
 */
void Game::updateMouseState(int button, int action, int mods) {
    if (!this->_isRunning) {
        return;
    }
    input->_emitMouseButton(button, action, mods);
}
void Game::updateMousePos(double xpos, double ypos) {
    if (!this->_isRunning) {
        return;
    }
    input->_emitMouseMove(xpos, ypos);
}
void Game::updateKeyState(int key, int scancode, int action, int mods) {
    if (!this->_isRunning) {
        return;
    }
    /* input->_onKey(key, scancode, action, mods);*/
}
void Game::updateScroll(double xoffset, double yoffset) {
    if (!this->_isRunning) {
        return;
    }
    input->_emitScroll(xoffset, yoffset);
}
void Game::updateTouch(int action, float x, float y) {
    if (!this->_isRunning) {
        return;
    }
    //		LOGI("touch:%d,%f,%f ", action, x, y);
    input->_emitTouch(action, x, y);
}
void Game::windowMinify() {
    BooGfx::GfxManager::getInstance()->resize(0, 0);
    Boo::event->emit(Boo::EventEngine_Window_Minimize);
    this->stop();
}
void Game::windowRestore() {
    Boo::event->emit(Boo::EventEngine_Window_Restore);
    this->start();
}

Game::~Game() {}

} // namespace Boo
// void Game::_tickPlatform()
// {
// 	// if (this->_windows != nullptr)
// 	// {
// 	// 	this->_windows->tick();
// 	// }
// 	// else if (this->_macos != nullptr)
// 	// {
// 	// 	this->_macos->tick();
// 	// }
// 	// else if (this->_android != nullptr)
// 	// {
// 	// 	this->_android->tick();
// 	// }
// 	// else if (this->_harmonyos != nullptr)
// 	// {
// 	// 	this->_harmonyos->tick();
// 	// }
// 	// else if (this->_linux != nullptr)
// 	// {
// 	// 	this->_linux->tick();
// 	// }
// }
// this->_initEvent();
// this->_initInput();
// this->_initAudio();
// this->_initScheduler();
// this->_initGfx();
// this->_initAssets();
// LocalUtil::init();
// this->_initProfiler();
