// https://chat.deepseek.com/a/chat/s/6acc0de2-2900-44a6-8cb8-4375f5e92b8e 结构调整参考
#pragma once
#include <iostream>
#include <memory> // 智能指针头文件
#include <thread> // 线程头文件
#include <string>
#include <mutex>
#include <thread>
#include <future>
#include <utility>

class Windows;
class Android;
class MacOS;
class HarmonyOS;
class Linux;
class Game;
namespace Boo
{
    struct InitConfig;
}
class Engine
{
    private :
        std::thread m_engineThread;

public:
    Engine(std::string projectName);
    /**
     * macos 平台下传入内置的MacOS封装
     * @param macos MacOS封装
     */
    void init(MacOS *platform);
    /**
     * windows 平台下传入内置的Windows封装
     * @param windows Windows封装
     */
    void init(Windows *platform);
    /**
     * android 平台下传入内置的Android封装
     * @param android Android封装
     */
    void init(Android *platform);
    /**
    * harmonyos 平台下传入内置的HarmonyOS封装
    * @param platform
    */
    void init(HarmonyOS *platform);
    void loop();
    ~Engine();
};
