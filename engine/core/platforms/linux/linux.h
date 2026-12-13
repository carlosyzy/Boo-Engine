#pragma once
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <functional>
#include <mutex>
#include <atomic>
#include "core/gfx/gfx-manager.h"
#include "core/builtin/platform.h"
#include "vulkan/vulkan_core.h"
#if defined(BOO_PLATFORM_LINUX)
   #include <GLFW/glfw3.h>
   #include <dlfcn.h> 
#endif
namespace Boo
{
    struct WindowConfig;
}
class Linux
{
private:
    int _localWidth;
	int _localHeight;
    int _physicalWidth;
    int _physicalHeight;
	std::string _title = "";
	bool _isFullscreen = false;
	std::string _icon = "";
    void _initGLFW();
private:
    PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr = nullptr;
    void _initVulkan();
private:
    std::string _assetsRoot = "";
    void _initAssetsRoot();
private:
#if defined(BOO_PLATFORM_LINUX)
    GLFWwindow *_glfwWindow = nullptr;
#endif

public:
    Linux(Boo::WindowConfig windowConfig);
    const int getLocalWidth();
    const int getLocalHeight();
    const int getPhysicalWidth();
    const int getPhysicalHeight();
    std::string getAssetsRoot();
    void onCursorPos(double xpos, double ypos);
    void onMouseButton(int button, int action, int mods);
    void onKey(int key, int scancode, int action, int mods);
    void onScroll(double xoffset, double yoffset);
    void close();
	void tick();
    std::vector<std::string> getAssetPathFiles(const std::string &path);
    void loadImage(const std::string &path,std::vector<uint8_t> &pixels, int &width, int &height, int &channels);
    void loadText(const std::string &path, std::string &text);
    void loadBinary(const std::string &path, std::vector<uint8_t> &bytes);
    void getLocalCachePath(std::string &path);
    void destroy();
    ~Linux();

public:
#if defined(BOO_PLATFORM_LINUX)
    GLFWwindow *getGLFWWindow();
    static void cursorPosCallback(GLFWwindow *window, double xpos, double ypos);
    static void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
    static void windowSizeCallback(GLFWwindow *window, int width, int height);
    static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
    static void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);
    static void windowCloseCallback(GLFWwindow *window);
    void onWindowSize();
#endif
};
