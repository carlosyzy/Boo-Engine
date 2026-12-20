#pragma once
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
#include "log.h"

#include "core/gfx/gfx-manager.h"
#include "core/private/platform.h"
#include "vulkan/vulkan_core.h"
#if defined(BOO_PLATFORM_HARMONYOS)
#include <dlfcn.h>
#include <native_window/external_window.h>
#include <js_native_api.h>
#include <js_native_api_types.h>
#include "rawfile/raw_file_manager.h"
#endif
class HarmonyOS {
private:
    int _width;
    int _height;
    std::string _localFilesPath;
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
            LOGE("[HarmonyOS]::%s", pCallbackData->pMessage);
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
            LOGW("[HarmonyOS]::%s", pCallbackData->pMessage);
		return VK_FALSE;
	}
    void _initVulkan();

private:
#if defined(BOO_PLATFORM_HARMONYOS)
    NativeResourceManager *_nativeResMgr=nullptr;
    OHNativeWindow *_nativeWindow = nullptr;
#endif
public:
#if defined(BOO_PLATFORM_HARMONYOS)
    HarmonyOS(NativeResourceManager *mNativeResMgr,std::string localFilesPath);
    NativeResourceManager *getOHResourceManager();
    void setANativeWindow(OHNativeWindow *g_nativeWindow);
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
    ~HarmonyOS();    
};