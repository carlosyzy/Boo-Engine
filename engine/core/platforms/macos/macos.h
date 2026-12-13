#pragma once
#include "log.h"
#include <iostream>
#include <functional>
#include <filesystem>
#include <fstream>
#include <vector>
#include <mutex>
#include <atomic>
#include <thread>
#include <future>
#include <utility>
#include "core/builtin/platform.h"
#include "vulkan/vulkan_core.h"
#if defined(BOO_PLATFORM_MACOS) // ← 改为 #elif
#include <GLFW/glfw3.h>
#include <limits.h>
#include <mach-o/dyld.h>
#include <unistd.h>
#include <dlfcn.h>
#endif
struct MacOSConfig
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
};
class MacOS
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
	void _initGLFW();

private:
	PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr;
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
            LOGE("[Boo:MacOS]::%s", pCallbackData->pMessage);
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
            LOGW("[Boo:MacOS]::%s", pCallbackData->pMessage);
		return VK_FALSE;
	}
	void _initVulkan();
private:
	std::string _assetsRoot = "";
	void _initAssetsRoot();
	std::string _localCacheRoot = "";
	void _initLocalCaches();

private:
#if defined(BOO_PLATFORM_MACOS)
	GLFWwindow *_glfwWindow = nullptr;
#endif

public:
	MacOS(MacOSConfig config);
	void setVKSurfaceKHR();
	const int getLogicalWidth();
	const int getLogicalHeight();
	const int getPhysicalWidth();
	const int getPhysicalHeight();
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
	// std::vector<std::string> getAssetPathFiles(const std::string &path);
	// void loadImage(const std::string &path, std::vector<uint8_t> &pixels, int &width, int &height, int &channels);
	// void loadText(const std::string &path, std::string &text);
	// void loadBinary(const std::string &path, std::vector<uint8_t> &bytes);
	// void getLocalCache(std::string &path, std::string &cache);
	// void updateLocalCache(std::string cache);
	void destroy();
	~MacOS();

public:
#if defined(BOO_PLATFORM_MACOS)
	GLFWwindow *getGLFWWindow();
	static void cursorPosCallback(GLFWwindow *window, double xpos, double ypos);
	static void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
	static void windowSizeCallback(GLFWwindow *window, int width, int height);
	static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
	static void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);
	static void windowCloseCallback(GLFWwindow *window);
	static void windowIconifyCallback(GLFWwindow *window, int iconified);
	void onWindowSize();
	void onWindowIconify(int iconified);
	void onWindowClose();

#endif
};

// class MacOS {
// public:
//     std::string getAssetsRoot() const {
//         std::shared_lock lock(_assetsMutex);
//         return _assetsRoot;
//     }
//     void setAssetsRoot(std::string v) {
//         std::unique_lock lock(_assetsMutex);
//         _assetsRoot = std::move(v);
//     }
// private:
//     mutable std::shared_mutex _assetsMutex;
//     std::string _assetsRoot;
// };