#include "engine.h"
#include "boo.h"
#include "log.h"
#include "core/game.h"
#include "core/private/platform.h"      //内置平台判断
#include "core/platforms/windows/windows.h"     //windows下的窗口封装
#include "core/platforms/android/android.h"     //android下的窗口封装
#include "core/platforms/macos/macos.h"         //macos下的窗口封装
#include "core/platforms/harmonyos/harmonyos.h" //harmonyos下的窗口封装
#include "core/platforms/linux/linux.h"         //linux下的窗口封装
#define STB_IMAGE_IMPLEMENTATION
#include "libs/include/stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "libs/include/stb/stb_image_write.h"
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX) || defined(BOO_PLATFORM_ANDROID)
#define MINIAUDIO_IMPLEMENTATION
#include "libs/include/miniaudio/miniaudio.h"
#endif

Engine::Engine(std::string projectName)
{
    LOGI("[Boo:Engine]::Initialize engine");
    std::promise<void> created;
    auto ready = created.get_future();
    m_engineThread = std::thread([created = std::move(created), projectName = std::move(projectName)]() mutable
                                 {
		Boo::game = new Boo::Game(projectName);
		created.set_value(); // 先通知主线程 Game 已创建
		Boo::game->loop(); });
    try
    {
        ready.get();
    }
    catch (...)
    {
        m_engineThread.join();
        throw;
    }
}
/**
 * @brief 初始化引擎
 * @param platform 平台封装
 * */
void Engine::init(MacOS *platform)
{
    LOGI("[Boo:Engine]::Initialize macOS");
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([platform, done](Boo::Game &game) mutable
                    {
    game.init(platform);
    done->set_value(); });
    fut.get();
    platform->setVKSurfaceKHR();
}
void Engine::init(Windows *platform)
{
    LOGI("[Boo:Engine]::Initialize Windows");
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([platform, done](Boo::Game &game) mutable
                    {
    game.init(platform);
    done->set_value(); });
    fut.get();
    platform->setVKSurfaceKHR();
}
void Engine::init(Android *platform)
{
    LOGI("[Boo:Engine]::Initialize Android");
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([platform, done](Boo::Game &game) mutable
                    {
    game.init(platform);
    done->set_value(); });
    fut.get();
}
void Engine::init(HarmonyOS *platform)
{
    LOGI("[Boo:Engine]::Initialize HarmonyOS");
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([platform, done](Boo::Game &game) mutable
                    {
    game.init(platform);
    done->set_value(); });
    fut.get();
}
void Engine::loop()
{
    if (m_engineThread.joinable())
    {
        m_engineThread.join();
    }
}
Engine::~Engine()
{
}
// Boo::game = new Boo::Game();
//
// auto task = std::make_shared<std::packaged_task<void(Boo::Game &)>>(
//     [platform](Boo::Game &game) mutable
//     {
//         game.init(platform);
//     });
// auto task=[platform](){
//     Boo::game->init(platform);
// };
// auto ready = task.get_future();

// auto ready = task->get_future();

// Boo::game->post([task](Boo::Game &game)
//                 { (*task)(game); });

// ready.get();
// void Engine::init(Android* platform, Boo::InitConfig& config)
// {
// 	LOGI("[Engine]:INIT ANDROID");
// 	Boo::game = new Boo::Game();
// 	Boo::game->init(platform, config);
// }
// void Engine::init(MacOS* platform, Boo::InitConfig& config)
// {
// 	LOGI("[Engine]:INIT MACOS");
// 	Boo::game = new Boo::Game();
// 	Boo::game->init(platform, config);
// }
// void Engine::init(HarmonyOS* platform, Boo::InitConfig& config)
// {
// 	LOGI("[Engine]:INIT HARMONYOS");
// 	Boo::game = new Boo::Game();
// 	Boo::game->init(platform, config);
// }
// void Engine::init(Linux* platform, Boo::InitConfig& config)
// {
// 	LOGI("[Engine]:INIT LINUX");
// 	Boo::game = new Boo::Game();
// 	Boo::game->init(platform, config);
// }

// bool Engine::isRunning() {
// 	return  !Boo::game->getIsClose();
// }
// /**
//  * @brief 引擎更新
//  */
// void Engine::tick()
// {
// 	if (Boo::game == nullptr)
// 		return;
// 	Boo::game->tick();
// }
