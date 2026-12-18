#pragma once
#include <string>
#include <iostream>
#include <functional>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <deque>
#include "vulkan/vulkan_core.h"
class Windows;
class MacOS;
class Android;
class HarmonyOS;
class Linux;
namespace Boo
{
    class Scene;
    class Camera;
    class Node;
    class Node3D;
    class Node2D;
    class Renderer;
    class Component;
    class ObjectDestory;

    enum class UIDesignFitMode
    {
        /**
         * 无适配(宽度和高度都不变,常用于全屏游戏)
         */
        None,
        /**
         * 宽适配(宽度不变，高度按比例缩放,超出部分裁剪,常用于竖屏游戏)
         */
        Width,
        /**
         * 高适配(高度不变，宽度按比例缩放,超出部分裁剪,常用于横屏游戏)
         */
        Height,
        /**
         * 全屏适配(宽度和高度都按比例缩放,超出部分裁剪,常用于全屏游戏)
         */
        Full,
    };
    struct WindowConfig
    {
        /**
         * @brief 窗口标题
         */
        std::string title;
        /**
         * @brief 窗口图标
         */
        std::string icon;
        /**
         * @brief 窗口宽度
         */
        int width;
        /**
         * @brief 窗口高度
         */
        int height;
        /**
         * @brief 窗口是否全屏
         */
        bool isFullscreen;
    };

    struct InitConfig
    {
        /**
         * @brief 游戏名称
         */
        std::string name;
        /**
         * @brief 帧率
         */
        int fps;
        /**
         * @brief 设计宽度
         */
        int designWidth;
        /**
         * @brief 设计高度
         */
        int designHeight;
        /**
         * @brief 适配模式
         */
        UIDesignFitMode fitMode;
        /**
         * @brief 启动页时间
         */
        float alphaTime;
    };
    class Game
    {
    private:
        /**
         * @brief 互斥锁
         */
         std::mutex _queueMutex;
         /**
          * @brief 待执行任务的队列
          */
         std::deque<std::function<void(Game&)>> _jobs;
         /**
          * @brief 让线程等待和被唤醒的工具
          */
         std::condition_variable _queueCv;
    public:
        void post(std::function<void(Game&)> job);
    private:
        float _alphaTime;
        /**
         * @brief 时间间隔
         */
        long long _deltaTime;
        /**
         * @brief 引擎设置帧率
         */
        int _frameRate;
        /**
         * @brief 实际帧率
         */
        int _fps;
    private:
        /**
         * @brief 当前场景
         */
        Scene *_curScene;
        // /**
        //  * @brief 清理场景
        //  */
        // Scene *_prevScene;
    private:
        // 清理对象相关
        ObjectDestory *_objectDestory;

    private:
        // 平台相关
        Windows *_windows;
        MacOS *_macos;
        Android *_android;
        HarmonyOS *_harmonyos;
        Linux *_linux;
    private:
        /**
         * @brief 游戏名称
         */
        std::string _name;
        bool _isClose;
        bool _isStarted;
        bool _isRunning;
    private:
        /**
         * @brief 初始化游戏设置
         */
        void _initSetting();
        /**
         * @brief 初始化本地缓存
         */
        void _initLocalCaches();
        /**
         * @brief 初始化渲染系统
         */
        void _initRenderer();
        /**
         * @brief 初始化透明度系统
         */
        void _initAlpha();
    private:
        void _tickPlatform();
        void _tickMain();
        void _update(float &dt);
        void _systemUpdate(float &dt);
        void _lateUpdate(float &dt);
        void _renderUpdate(float &dt);
        void _clearUpdate(float &dt);
    public:
       std::string getName();
    public:
        Game(std::string projectName);
        ~Game();
        void init(Windows *platform);
        void init(MacOS *platform);
        void init(Android *platform);
        void init(HarmonyOS *platform);
        void init(Linux *platform);
        void setVKSurfaceKHR(VkSurfaceKHR surface,int logicalWidth, int logicalHeight, int physicalWidth, int physicalHeight);
        void destroyVKSurfaceKHR();
        Windows *getWindows();
        MacOS *getMacOS();
        Android *getAndroid();
        HarmonyOS *getHarmonyOS();
        Linux *getLinux();
       

        void setFrameRate(int frameRate);
        const int getFrameRate();
        const int getFps();
        Scene *getScene();
        void openScene(Scene *scene);
        void resize(int logicalWidth, int logicalHeight, int physicalWidth, int physicalHeight);
    public:
        void start();
        void stop();
        void close();
        void loop();
    public:
        void addCompClearCaches(Component *comp);
        void addNodeClearCaches(Node *node);
    public:
        /**
         * @brief 更新鼠标状态
         *
         * @param button 鼠标按钮 0:左键 1:右键 2:中键
         * @param action 鼠标操作 0:抬起 1:按下
         * @param mods 键盘修饰键 0:无 1:Shift 2:Ctrl 3:Alt
         */
        void updateMouseState(int button, int action, int mods);
        /**
         * @brief 更新鼠标位置
         *
         * @param xpos 鼠标X坐标
         * @param ypos 鼠标Y坐标
         */
        void updateMousePos(double xpos, double ypos);
        /**
         * @brief 更新键盘状态
         *
         * @param key 键盘键值
         * @param scancode 键盘扫描码
         * @param action 键盘操作 0:抬起 1:按下
         * @param mods 键盘修饰键 0:无 1:Shift 2:Ctrl 3:Alt
         */
        void updateKeyState(int key, int scancode, int action, int mods);
        /**
         * @brief 更新滚动状态
         *
         * @param xoffset 滚动X偏移量
         * @param yoffset 滚动Y偏移量
         */
        void updateScroll(double xoffset, double yoffset);
        /**
         * @brief 更新触摸状态
         * @param action 触摸操作 0:抬起 1:按下
         * @param x 触摸X坐标
         * @param y 触摸Y坐标
         */
        void updateTouch(int action, float x, float y);
        /**
         * @brief 窗口最小化
         */
        void windowMinify();
        /**
         * @brief 窗口恢复
         */ 
        void windowRestore();
    };

} // namespace Boo