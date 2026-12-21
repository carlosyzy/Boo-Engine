#pragma once
#include "log.h"
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <functional>
#include <mutex>
#include <atomic>
#include <thread>
#include <future>
#include <utility>
#include "core/private/platform.h"
#include "vulkan/vulkan_core.h"
#if defined(BOO_PLATFORM_WINDOWS)
    #include <stdlib.h>
    #define NOMINMAX // 禁用 Windows 头文件中定义的 min 和 max 宏。
    #include <GLFW/glfw3.h>
    #include <windows.h>
    typedef const char* LPCSTR;
    typedef struct HINSTANCE__* HINSTANCE;
    typedef HINSTANCE HMODULE;
    #if defined(_MINWINDEF_)
        /* minwindef.h defines FARPROC, and attempting to redefine it may conflict with -Wstrict-prototypes */
    #elif defined(_WIN64)
        typedef __int64 (__stdcall* FARPROC)(void);
    #else
        typedef int (__stdcall* FARPROC)(void);
    #endif
#endif
struct WindowsConfig
{
	/**
	 * @brief 窗口名称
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
};
class Windows
{
private:
    /**
	 * @brief 逻辑窗口大小
	 * @return int 
	 */
	int _logicalWidth;
	/**
	 * @brief 逻辑窗口高度
	 * @return int 
	 */
	int _logicalHeight;
	/**
	 * @brief 物理窗口宽度
	 * @return int
	 */
	int _physicalWidth;
	/**
	 * @brief 物理窗口高度
	 * @return int 
	 */
	int _physicalHeight;
	std::string _title = "";
	bool _isFullscreen = false;
	std::string _icon = "";
#if defined(BOO_PLATFORM_WINDOWS)
    HICON _largeIcon = nullptr;
    HICON _smallIcon = nullptr;
#endif
    void _initGLFW();
private:
    PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr = nullptr;
    /**
	 * @brief Vulkan实例句柄
	 */
	VkInstance _vkinstance;
	/**
	 * @brief Vulkan表面句柄
	 *  用于显示的窗口句柄
	 */
	VkSurfaceKHR _surface;
    VkDebugUtilsMessengerEXT _debugMessenger;
	static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity, VkDebugUtilsMessageTypeFlagsEXT messageType,
														const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData, void *pUserData)
	{
		if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
            LOGE("[Boo:Windows]::%s", pCallbackData->pMessage);
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
            LOGW("[Boo:Windows]::%s", pCallbackData->pMessage);
		return VK_FALSE;
	}
    void _initVulkan();
private:
    std::string _assetsRoot = "";
    void _initAssetsRoot();
    std::string _localCacheRoot = "";
	void _initLocalCaches();
private:
#if defined(BOO_PLATFORM_WINDOWS)
    GLFWwindow *_glfwWindow = nullptr;
#endif

public:
    Windows(WindowsConfig config);
	void setVKSurfaceKHR();
    const int getLogicalWidth() const;
    const int getLogicalHeight() const;
    const int getPhysicalWidth() const;
    const int getPhysicalHeight() const;
    /**
	 * @brief 获取 Vulkan 实例创建函数指针
	 * @return PFN_vkGetInstanceProcAddr
	 */
	 PFN_vkGetInstanceProcAddr getGetInstanceProcAddr();
	/**
	 * @brief 获取 Vulkan 实例句柄
	 * @return VkInstance
	 */
	 VkInstance getVkInstance();
    /**
	 * @brief 获取资产根目录
	 * @return std::string&
	 */
	const std::string& getAssetsRoot();
	/**
	 * @brief 获取本地缓存根目录
	 * @return std::string&
	 */ 
	const std::string& getLocalCacheRoot();
    
    void onCursorPos(double xpos, double ypos);
    void onMouseButton(int button, int action, int mods);
    void onKey(int key, int scancode, int action, int mods);
    void onScroll(double xoffset, double yoffset);
	void loop();
    void destroy();
    ~Windows();

public:
#if defined(BOO_PLATFORM_WINDOWS)
    GLFWwindow *getGLFWWindow();
    static void cursorPosCallback(GLFWwindow *window, double xpos, double ypos);
    static void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
    static void windowSizeCallback(GLFWwindow *window, int width, int height);
    static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
    static void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);
    static void windowCloseCallback(GLFWwindow *window);
    static void windowIconifyCallback(GLFWwindow* window, int iconified);
    void onWindowSize();
	void onWindowIconify(int iconified);
	void onWindowClose();
    
#endif
};
