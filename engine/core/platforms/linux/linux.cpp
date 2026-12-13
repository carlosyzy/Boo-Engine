
#include "linux.h"
#include "boo.h"
#include "log.h"
#include "libs/include/stb/stb_image.h"
#include "core/game.h"


Linux::Linux(Boo::WindowConfig windowConfig)
{
    LOGI("[Boo:Linux]::INIT LINUX");
    this->_localWidth = windowConfig.width;
    this->_localHeight = windowConfig.height;
    this->_physicalWidth = windowConfig.width;
    this->_physicalHeight = windowConfig.height;
    this->_title = windowConfig.title;
    this->_isFullscreen = windowConfig.isFullscreen;
    this->_icon = windowConfig.icon;
    this->_initGLFW();
    this->_initVulkan();
    this->_initAssetsRoot();
}
void Linux::_initGLFW()
{
#if defined(BOO_PLATFORM_LINUX)
    this->_glfwWindow = nullptr;
    
    glfwSetErrorCallback([](int error, const char* desc) {
        LOGE("[Boo:Linux]::GLFW error %d: %s", error, desc);
    });
    if (!glfwInit())
    {
        LOGE("[Boo:Linux]::GLFW INIT FAIL.");
        return;
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    //glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // 窗口不可调整大小
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);  // 确保可见
    glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);  // 窗口装饰
    // 透明窗口
    //const int C_GLFW_TRANSPARENT_FRAMEBUFFER = 131082;
    // glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);

    int platform = glfwGetPlatform();
    LOGI("[Boo:Linux]::GLFW platform: %d , %d", platform, GLFW_PLATFORM_WAYLAND);
    // 创建窗口
    this->_glfwWindow = glfwCreateWindow(this->_width, this->_height, "BooEngine", nullptr, nullptr);
    if (!this->_glfwWindow)
    {
        glfwTerminate();
        return;
    }
    // 创建后强制获取焦点
    glfwShowWindow(this->_glfwWindow);
    glfwFocusWindow(this->_glfwWindow);  // ← 强制获取焦点
  
    glfwSetWindowUserPointer(this->_glfwWindow, this);
    glfwSetCursorPosCallback(this->_glfwWindow, Linux::cursorPosCallback);
    glfwSetMouseButtonCallback(this->_glfwWindow, Linux::mouseButtonCallback);
    glfwSetKeyCallback(this->_glfwWindow, Linux::keyCallback);
    glfwSetWindowSizeCallback(this->_glfwWindow, Linux::windowSizeCallback);
    glfwSetScrollCallback(this->_glfwWindow, Linux::scrollCallback);
    glfwSetWindowCloseCallback(this->_glfwWindow, Linux::windowCloseCallback);
    this->onWindowSize();
#endif
}
void Linux::_initAssetsRoot()
{
#if defined(BOO_PLATFORM_LINUX)
    // Linux 使用 /proc/self/exe 获取可执行文件路径
    char exePath[PATH_MAX] = {0};
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    
    if (len != -1) {
        exePath[len] = '\0';  // 确保字符串结尾
        this->_assetsRoot = std::filesystem::path(exePath).parent_path().string();
        this->_assetsRoot += "/assets";
        LOGI("[Boo:Linux]::Assets root: %s", this->_assetsRoot.c_str());
    } else {
        // 备用方案：使用当前工作目录
        char cwd[PATH_MAX] = {0};
        if (getcwd(cwd, sizeof(cwd)) != nullptr) {
            this->_assetsRoot = std::string(cwd) + "/assets";
            LOGW("[Boo:Linux]::Using current working directory for assets: %s", this->_assetsRoot.c_str());
        } else {
            LOGE("[Boo:Linux]::Failed to get assets root path!");
            this->_assetsRoot = "./assets";  // 最后备用
        }
    }
#endif
}
void Linux::_initVulkan()
{
#if defined(BOO_PLATFORM_LINUX)
    this->_vkGetInstanceProcAddr = nullptr;
    int flags = RTLD_NOW | RTLD_LOCAL;
	void* module = dlopen("libvulkan.so.1", flags);
    if (!module)
		module = dlopen("libvulkan.so.1.4.350", flags);
	if (!module)
		module = dlopen("libvulkan.so", flags);
	if (module != nullptr) {
        LOGI("[Boo:Linux]::Vulkan library loaded successfully");
        this->_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)dlsym(module, "vkGetInstanceProcAddr");
    } else {
        LOGE("[Boo:Linux]::Vulkan initialization Fail");
        return;
    }
    if (this->_vkGetInstanceProcAddr == nullptr) {
        return;
    }
    BooGfx::GfxManager::getInstance()->init(this->_vkGetInstanceProcAddr);
    BooGfx::GfxManager::getInstance()->createVulkanSurface(this->_glfwWindow,this->_width,this->_height);
#endif
}
#if defined(BOO_PLATFORM_LINUX)
GLFWwindow *Linux::getGLFWWindow()
{
    return this->_glfwWindow;
}
void Linux::cursorPosCallback(GLFWwindow *window, double xpos, double ypos)
{
    void *userPointer = glfwGetWindowUserPointer(window);
    if (userPointer == nullptr)
    {
        return;
    }
    Linux *manager = static_cast<Linux *>(userPointer);
    if (manager == nullptr)
    {
        return;
    }
    manager->onCursorPos(xpos, ypos);
}
void Linux::mouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
{
    void *userPointer = glfwGetWindowUserPointer(window);
    if (userPointer == nullptr)
    {
        return;
    }
    Linux *manager = static_cast<Linux *>(userPointer);
    if (manager == nullptr)
    {
        return;
    }
    manager->onMouseButton(button, action, mods);
}
void Linux::windowSizeCallback(GLFWwindow *window, int width, int height)
{
    void *userPointer = glfwGetWindowUserPointer(window);
    if (userPointer == nullptr)
    {
        return;
    }
    Linux *manager = static_cast<Linux *>(userPointer);
    if (manager == nullptr) // 检查非空
    {
        return;
    }
    manager->onWindowSize();
};
void Linux::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    void *userPointer = glfwGetWindowUserPointer(window);
    if (userPointer == nullptr)
    {
        return;
    }
    Linux *manager = static_cast<Linux *>(userPointer);
    if (manager == nullptr) // 检查非空
    {
        return;
    }
    manager->onKey(key, scancode, action, mods);
}
void Linux::scrollCallback(GLFWwindow *window, double xoffset, double yoffset)
{
    void *userPointer = glfwGetWindowUserPointer(window);
    if (userPointer == nullptr)
    {
        return;
    }
    Linux *manager = static_cast<Linux *>(userPointer);
    if (manager == nullptr) // 检查非空
    {
        return;
    }
    manager->onScroll(xoffset, yoffset);
}
void Linux::onWindowSize()
{
    glfwGetWindowSize(this->_glfwWindow, &this->_width, &this->_height);
    if (Boo::game != nullptr) {
        Boo::game->resize(this->_width, this->_height);
    }
    BooGfx::GfxManager::getInstance()->resize(this->_width, this->_height);
};
void Linux::windowCloseCallback(GLFWwindow *window)
{
    if (Boo::game == nullptr)
        return;
    LOGI("[Boo:Linux]::GLFW BTN CLOSE");
    Boo::game->close();
}
#endif
void Linux::onCursorPos(double xpos, double ypos)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新鼠标位置
    Boo::game->updateMousePos(xpos, ypos);
};
void Linux::onMouseButton(int button, int action, int mods)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新鼠标状态
    Boo::game->updateMouseState(button, action, mods);
};
void Linux::onKey(int key, int scancode, int action, int mods)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新键盘状态
    Boo::game->updateKeyState(key, scancode, action, mods);
}
void Linux::onScroll(double xoffset, double yoffset)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新滚动状态
    Boo::game->updateScroll(xoffset, yoffset);
}

void Linux::close()
{
#if defined(BOO_PLATFORM_LINUX)
    // LOGI("[MacOS]:CLOSE");
    if (this->_glfwWindow != nullptr && !glfwWindowShouldClose(this->_glfwWindow))
    {
        // LOGI("[MacOS]:GLFW CLOSE");
        glfwSetWindowShouldClose(this->_glfwWindow, true);
    }
#endif
}
void Linux::tick()
{
#if defined(BOO_PLATFORM_LINUX)
    if (this->_glfwWindow != nullptr && !glfwWindowShouldClose(this->_glfwWindow))
    {
        glfwPollEvents();
    }else{
        LOGI("[Boo:Linux]::GLFW CLOSE");
    }
#endif
}
const int Linux::getLocalWidth()
{
    return this->_localWidth;
}
const int Linux::getLocalHeight()
{
    return this->_localHeight;
}
const int Linux::getPhysicalWidth()
{
    return this->_physicalWidth;
}
const int Linux::getPhysicalHeight()
{
    return this->_physicalHeight;
}


std::string Linux::getAssetsRoot()
{
    return this->_assetsRoot;
}
std::vector<std::string> Linux::getAssetPathFiles(const std::string &path)
{
    std::filesystem::path rootPath(this->_assetsRoot);
    std::filesystem::path fullPath = (rootPath / path);
    std::vector<std::string> assetFiles;
    if (!std::filesystem::exists(fullPath) || !std::filesystem::is_directory(fullPath)) {
        return assetFiles;
    }
    try {
        for (const auto &entry : std::filesystem::directory_iterator(fullPath)) {
            // 只添加文件，排除目录
            if (std::filesystem::is_regular_file(entry.status())) {
                std::filesystem::path relativePath = std::filesystem::relative(entry.path(), rootPath);
                assetFiles.push_back(relativePath.generic_string());
            }
        }
    } catch (const std::filesystem::filesystem_error&) {
        return {};
    }
    
    return assetFiles;
}
void Linux::loadImage(const std::string &path, std::vector<uint8_t> &pixels, int &width, int &height, int &channels)
{
    width = 0;
    height = 0;
    channels = 0;
    std::filesystem::path fullPath = (std::filesystem::path(this->_assetsRoot) / path).generic_string();
    if (!std::filesystem::exists(fullPath))
    {
        LOGE("[Boo:Linux]::Asset file not found (path: %s)", fullPath.c_str());
        return;
    }
    const void *_pixels = stbi_load(fullPath.string().c_str(), &width, &height, &channels, STBI_rgb_alpha);
    if (_pixels == nullptr)
    {
        LOGE("[Boo:Linux]::Failed to load texture asset (path: %s)", fullPath.c_str());
        return;
    }
    channels = STBI_rgb_alpha;
    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels), static_cast<const uint8_t *>(_pixels) + (width * height * channels));
    stbi_image_free((void *)_pixels);
}
void Linux::loadText(const std::string &path, std::string &text)
{
    text = "";
    std::filesystem::path fullPath = (std::filesystem::path(this->_assetsRoot) / path).generic_string();
    if (!std::filesystem::exists(fullPath))
    {
        LOGE("[Boo:Linux]::Asset file not found (path: %s)", fullPath.c_str());
        return;
    }
    std::ifstream file(fullPath, std::ios::binary | std::ios::ate);
    if (!file.is_open())
    {
        LOGE("[Boo:Linux]::Failed to open file (path: %s)", fullPath.c_str());
        return;
    }
    size_t fileSize = static_cast<size_t>(file.tellg());
    text.resize(fileSize);
    file.seekg(0);
    file.read((char *)text.data(), fileSize);
    file.close();
}
void Linux::loadBinary(const std::string &path, std::vector<uint8_t> &bytes)
{
    bytes.clear();
    std::filesystem::path fullPath = (std::filesystem::path(this->_assetsRoot) / path).generic_string();
    if (!std::filesystem::exists(fullPath))
    {
        LOGE("[Boo:Linux]::Asset file not found (path: %s)", fullPath.c_str());
        return;
    }
    std::ifstream file(fullPath.string().c_str(), std::ios::binary | std::ios::ate);
    if (!file || !file.is_open())
    {
        LOGE("[Boo:Linux]::Failed to open file (path: %s)", fullPath.c_str());
        return;
    }
    size_t fileSize = static_cast<size_t>(file.tellg());
    bytes.resize(fileSize);
    file.seekg(0);
    file.read((char *)bytes.data(), fileSize);
    file.close();
}
void Linux::getLocalCachePath(std::string &path)
{
    // path = std::filesystem::path(this->_assetsRoot) / "local-cache.jsongeneric_string();
}
void Linux::destroy()
{
#if defined(BOO_PLATFORM_LINUX)
    glfwDestroyWindow(this->_glfwWindow);
    this->_glfwWindow = nullptr; // 避免野指针
    glfwTerminate();
#endif
}

Linux::~Linux()
{
}
