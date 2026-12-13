#pragma once
#include "log.h"
#include <string>
#include <vector>
#include <iostream>
#include <filesystem>
#include <thread>
#include <future>
#include <utility>
#include "core/gfx/gfx-manager.h"
#include "core/builtin/platform.h"
#include "vulkan/vulkan_core.h"
#if defined(BOO_PLATFORM_ANDROID)
#include <dlfcn.h>
#include <android/native_window.h>
#include <android/asset_manager.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#endif

class Android
{
private:
    int _width;
    int _height;
    std::string _localCacheRoot;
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
            LOGE("[Boo:Android]::%s", pCallbackData->pMessage);
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
            LOGW("[Boo:Android]::%s", pCallbackData->pMessage);
		return VK_FALSE;
	}
    void _initVulkan();
private:
#if defined(BOO_PLATFORM_ANDROID)
    ANativeWindow *_nativeWindow = nullptr;
    AAssetManager *_androidAssetsManager = nullptr;
#endif
public:
#if defined(BOO_PLATFORM_ANDROID)
    Android(AAssetManager *androidAssetsManager,std::string localFilesPath);  
    AAssetManager *getAndroidAssetsManager();
    void setANativeWindow(ANativeWindow *g_nativeWindow);
    void destroyANativeWindow();
#endif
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
	 * @brief 获取本地缓存根目录
	 * @return std::string&
	 */ 
	const std::string& getLocalCacheRoot();
    void updateSize();
    void onTouch(int action, float x, float y);
    void tick();
    // std::vector<std::string> getAssetPathFiles(const std::string &path);
    // void loadImage(const std::string &assetPath,std::vector<uint8_t> &pixels, int &width, int &height, int &channels);
    // void loadText(const std::string &assetPath, std::string &text);
    // void loadBinary(const std::string &assetPath, std::vector<uint8_t> &data);
    // void getLocalCache(std::string &path, std::string &cache);
    // void updateLocalCache(std::string cache);
    ~Android();
};
