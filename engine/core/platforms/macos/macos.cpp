
#include "macos.h"
#include "boo.h"
#include "core/game.h"
#include "libs/include/stb/stb_image.h"
#include "log.h"

MacOS::MacOS(MacOSConfig config) {
  this->_logicalWidth = config.width;
  this->_logicalHeight = config.height;
  this->_title = config.title;
  this->_isFullscreen = false;
  this->_icon = config.icon;
  // 初始化GLFW
  this->_initGLFW();
  // 初始化Vulkan
  this->_initVulkan();

  // 初始化资产根目录
  this->_initAssetsRoot();
  // 初始化本地缓存根目录
  this->_initLocalCaches();
}

void MacOS::_initGLFW() {
#if defined(BOO_PLATFORM_MACOS)
  this->_glfwWindow = nullptr;
  if (!glfwInit()) {
    return;
  }
  // glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // 窗口不可调整大小
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  // 透明窗口
  // const int C_GLFW_TRANSPARENT_FRAMEBUFFER = 131082;
  // glfwWindowHint(C_GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);
  // 创建窗口
  this->_glfwWindow =
      glfwCreateWindow(this->_logicalWidth, this->_logicalHeight,
                       this->_title.c_str(), nullptr, nullptr);
  if (!this->_glfwWindow) {
    glfwTerminate();
    return;
  }
  // glfwSwapBuffers(this->_glfwWindow);
  GLFWmonitor *monitor = glfwGetPrimaryMonitor();
  float xscale, yscale;
  glfwGetMonitorContentScale(monitor, &xscale, &yscale);
  // LOGI("[macOS]:Monitor scale: %f, %f", xscale, yscale);
  // glfwSetWindowTitle(this->_glfwWindow, this->_title.c_str());
  glfwSetWindowSizeLimits(this->_glfwWindow, this->_logicalWidth,
                          this->_logicalHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);
  glfwSetWindowUserPointer(this->_glfwWindow, this);
  glfwSetCursorPosCallback(this->_glfwWindow, MacOS::cursorPosCallback);
  glfwSetMouseButtonCallback(this->_glfwWindow, MacOS::mouseButtonCallback);
  glfwSetKeyCallback(this->_glfwWindow, MacOS::keyCallback);
  glfwSetWindowSizeCallback(this->_glfwWindow, MacOS::windowSizeCallback);
  glfwSetScrollCallback(this->_glfwWindow, MacOS::scrollCallback);
  glfwSetWindowCloseCallback(this->_glfwWindow, MacOS::windowCloseCallback);
  glfwSetWindowIconifyCallback(this->_glfwWindow, MacOS::windowIconifyCallback);
  glfwGetWindowSize(this->_glfwWindow, &this->_logicalWidth,
                    &this->_logicalHeight);
  glfwGetFramebufferSize(this->_glfwWindow, &this->_physicalWidth,
                         &this->_physicalHeight);
  float ratio = static_cast<float>(this->_physicalWidth) /
                static_cast<float>(this->_logicalWidth);
  ratio = ratio < 2.0f ? 2.0f : ratio;
  this->_physicalWidth = static_cast<int>(this->_logicalWidth * ratio);
  this->_physicalHeight = static_cast<int>(this->_logicalHeight * ratio);
  LOGI("[Boo:MacOS]::GLFW initialized");
#endif
}
void MacOS::_initVulkan() {
#if defined(BOO_PLATFORM_MACOS)
  this->_vkGetInstanceProcAddr = nullptr;
  void *module =
      dlopen("@loader_path/lib/libvulkan.1.dylib", RTLD_NOW | RTLD_LOCAL);
  if (module != nullptr) {
    this->_vkGetInstanceProcAddr =
        (PFN_vkGetInstanceProcAddr)dlsym(module, "vkGetInstanceProcAddr");
  } else {
    LOGE("[Boo:MacOS]::Vulkan initialization Fail");
    return;
  }
  LOGI("[Boo:MacOS]::Vulkan instance created");
  bool isVulkanValidationLayerEnabled = false;
  PFN_vkCreateInstance vkCreateInstance =
      (PFN_vkCreateInstance)this->_vkGetInstanceProcAddr(VK_NULL_HANDLE,
                                                         "vkCreateInstance");
  /**
   * 程序信息
   */
  VkApplicationInfo appInfo = {};
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "Boo Engine";
  appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName = "Boo Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion = VK_API_VERSION_1_2;

  /**
   * 实例信息
   */
  VkInstanceCreateInfo createInfo = {};
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  // macOS/iOS 需要 Portability Enumeration (MoltenVK)
  // VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR 是一个 Vulkan 扩展标识
  // 这个标识在 macOS/iOS 的 MoltenVK 中需要，但在 Android 上不需要
  createInfo.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
  createInfo.pApplicationInfo = &appInfo;
  uint32_t glfwExtensionCount = 0;
  const char **glfwExtensions =
      glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
  std::vector<const char *> extensions(glfwExtensions,
                                       glfwExtensions + glfwExtensionCount);
  extensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
  // 在 macOS 或 iOS 这类没有原生 Vulkan 驱动的系统上，需要通过 MoltenVK
  // 这样的兼容层，把 Vulkan API 调用“翻译”成 Apple 的 Metal API 才能运行
  extensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
  createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
  createInfo.ppEnabledExtensionNames = extensions.data();
  createInfo.enabledLayerCount = 0;
  createInfo.pNext = nullptr;
  if (isVulkanValidationLayerEnabled) {
    VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
    debugCreateInfo.sType =
        VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    debugCreateInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    debugCreateInfo.messageType =
        VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    debugCreateInfo.pfnUserCallback = this->debugCallback;

    std::vector<const char *> ValidationLayers = {
        "VK_LAYER_KHRONOS_validation"};
    createInfo.enabledLayerCount =
        static_cast<uint32_t>(ValidationLayers.size());
    createInfo.ppEnabledLayerNames = ValidationLayers.data();
    createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT *)&debugCreateInfo;

    VkDebugUtilsMessengerCreateInfoEXT createInfo;
    createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                             VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                             VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    createInfo.pfnUserCallback = this->debugCallback;
    auto func =
        (PFN_vkCreateDebugUtilsMessengerEXT)this->_vkGetInstanceProcAddr(
            this->_vkinstance, "vkCreateDebugUtilsMessengerEXT");
    if (func != nullptr) {
      func(this->_vkinstance, &createInfo, nullptr, &this->_debugMessenger);
    }
  }
  VkResult result = vkCreateInstance(&createInfo, nullptr, &this->_vkinstance);
  if (result != VK_SUCCESS) {
    LOGE("[Boo:MacOS]::Failed to create Vulkan instance");
    return;
  }
  LOGI("[Boo:MacOS]::Vulkan instance created");
  result = glfwCreateWindowSurface(this->_vkinstance, this->_glfwWindow,
                                   nullptr, &this->_surface);
  if (result != VK_SUCCESS) {
    LOGE("[Boo:MacOS]::Failed to create GLFW surface %d", int(result));
    return;
  }
  LOGI("[Boo:MacOS]::GLFW surface created");
#endif
}
PFN_vkGetInstanceProcAddr MacOS::getGetInstanceProcAddr() {
  return this->_vkGetInstanceProcAddr;
}
VkInstance MacOS::getVkInstance() { return this->_vkinstance; }
void MacOS::setVKSurfaceKHR() {
  if (Boo::game == nullptr || this->_surface == VK_NULL_HANDLE) {
    return;
  }
  VkSurfaceKHR surface = this->_surface;
  int logicalWidth = this->_logicalWidth;
  int logicalHeight = this->_logicalHeight;
  int physicalWidth = this->_physicalWidth;
  int physicalHeight = this->_physicalHeight;
  Boo::game->post([surface, logicalWidth, logicalHeight, physicalWidth,
                   physicalHeight](Boo::Game &game) mutable {
    game.setVKSurfaceKHR(surface, logicalWidth, logicalHeight, physicalWidth,
                         physicalHeight);
  });
}

void MacOS::_initAssetsRoot() {
  this->_assetsRoot = "";
#if defined(BOO_PLATFORM_MACOS)
  uint32_t size = 0;
  _NSGetExecutablePath(nullptr, &size);
  std::vector<char> buffer(size);
  if (_NSGetExecutablePath(buffer.data(), &size) == 0) {
    try {
      std::string appPath = std::string(buffer.data());
      this->_assetsRoot = std::filesystem::path(appPath).parent_path().string();
      // this->_assetsRoot += "/assets";
      // std::cout << "[macOS]:assets path:" << this->_assetsRoot << std::endl;
    } catch (const std::filesystem::filesystem_error &ex) {
      LOGE("[Boo:MacOS]::file system error: %s", ex.what());
    }
  }
#endif
}
const std::string &MacOS::getAssetsRoot() { return this->_assetsRoot; }
void MacOS::_initLocalCaches() {
  this->_localCacheRoot = "";
#if defined(BOO_PLATFORM_MACOS)
  namespace fs = std::filesystem;
  const char *home = std::getenv("HOME");
  if (!home) {
    LOGW("[Boo:MacOS]::HOME not set");
    return;
  }
  // 1. 拼目录：~/Library/Application Support/BooEngine/<gameName>
  fs::path dir = fs::path(home) / "Library" / "Application Support";
  this->_localCacheRoot = dir.string();
#endif
}
const std::string &MacOS::getLocalCacheRoot() { return this->_localCacheRoot; }

#if defined(BOO_PLATFORM_MACOS)
GLFWwindow *MacOS::getGLFWWindow() { return this->_glfwWindow; }
void MacOS::cursorPosCallback(GLFWwindow *window, double xpos, double ypos) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) {
    return;
  }
  manager->onCursorPos(xpos, ypos);
}
void MacOS::mouseButtonCallback(GLFWwindow *window, int button, int action,
                                int mods) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) {
    return;
  }
  manager->onMouseButton(button, action, mods);
}

void MacOS::keyCallback(GLFWwindow *window, int key, int scancode, int action,
                        int mods) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) // 检查非空
  {
    return;
  }
  manager->onKey(key, scancode, action, mods);
}
void MacOS::scrollCallback(GLFWwindow *window, double xoffset, double yoffset) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) // 检查非空
  {
    return;
  }
  manager->onScroll(xoffset, yoffset);
}
void MacOS::windowSizeCallback(GLFWwindow *window, int width, int height) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) // 检查非空
  {
    return;
  }
  manager->onWindowSize();
};
void MacOS::windowIconifyCallback(GLFWwindow *window, int iconified) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) // 检查非空
  {
    return;
  }
  manager->onWindowIconify(iconified);
}
void MacOS::windowCloseCallback(GLFWwindow *window) {
  void *userPointer = glfwGetWindowUserPointer(window);
  if (userPointer == nullptr) {
    return;
  }
  MacOS *manager = static_cast<MacOS *>(userPointer);
  if (manager == nullptr) // 检查非空
  {
    return;
  }
  manager->onWindowClose();
}
void MacOS::onWindowSize() {
  glfwGetWindowSize(this->_glfwWindow, &this->_logicalWidth,
                    &this->_logicalHeight);
  glfwGetFramebufferSize(this->_glfwWindow, &this->_physicalWidth,
                         &this->_physicalHeight);
  float ratio = static_cast<float>(this->_physicalWidth) /
                static_cast<float>(this->_logicalWidth);
  ratio = ratio < 2.0f ? 2.0f : ratio;
  this->_physicalWidth = static_cast<int>(this->_logicalWidth * ratio);
  this->_physicalHeight = static_cast<int>(this->_logicalHeight * ratio);
  if (Boo::game == nullptr) {
    return;
  }
  int logicalWidth = this->_logicalWidth;
  int logicalHeight = this->_logicalHeight;
  int physicalWidth = this->_physicalWidth;
  int physicalHeight = this->_physicalHeight;
  Boo::game->post([logicalWidth, logicalHeight, physicalWidth,
                   physicalHeight](Boo::Game &game) mutable {
    Boo::game->resize(logicalWidth, logicalHeight, physicalWidth,
                      physicalHeight);
  });
};
void MacOS::onWindowClose() {
  if (Boo::game == nullptr) {
    return;
  }
  LOGI("[Boo:MacOS]::GLFW BTN CLOSE");
  auto done = std::make_shared<std::promise<void>>();
  auto fut = done->get_future();
  Boo::game->post([done](Boo::Game &game) mutable {
    game.destroyVKSurfaceKHR();
    done->set_value();
  });
  fut.get();
}
void MacOS::onWindowIconify(int iconified) {
  if (iconified == GLFW_TRUE) {
    // 窗口被最小化：可以暂停渲染、降低 CPU 占用
    LOGI("[Boo:MacOS]::GLFW BTN MINIFY");
    this->_logicalWidth = 0;
    this->_logicalHeight = 0;
    this->_physicalWidth = 0;
    this->_physicalHeight = 0;
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([done](Boo::Game &game) mutable {
      game.windowMinify();
      done->set_value();
    });
    fut.get();
  } else {
    // 窗口被恢复：可以恢复渲染
    LOGI("[Boo:MacOS]::GLFW BTN RESTORE");
    glfwGetWindowSize(this->_glfwWindow, &this->_logicalWidth,
                      &this->_logicalHeight);
    glfwGetFramebufferSize(this->_glfwWindow, &this->_physicalWidth,
                           &this->_physicalHeight);
    float ratio = static_cast<float>(this->_physicalWidth) /
                  static_cast<float>(this->_logicalWidth);
    ratio = ratio < 2.0f ? 2.0f : ratio;
    this->_physicalWidth = static_cast<int>(this->_logicalWidth * ratio);
    this->_physicalHeight = static_cast<int>(this->_logicalHeight * ratio);
    LOGI("[Boo:MacOS]::Window size: %d, %d", this->_logicalWidth,
         this->_logicalHeight);
    LOGI("[Boo:MacOS]::Framebuffer size: %d, %d", this->_physicalWidth,
         this->_physicalHeight);
    if (Boo::game == nullptr) {
      return;
    }
    int logicalWidth = this->_logicalWidth;
    int logicalHeight = this->_logicalHeight;
    int physicalWidth = this->_physicalWidth;
    int physicalHeight = this->_physicalHeight;
    Boo::game->post([logicalWidth, logicalHeight, physicalWidth,
                     physicalHeight](Boo::Game &game) mutable {
      game.resize(logicalWidth, logicalHeight, physicalWidth, physicalHeight);
      game.windowRestore();
    });
  }
}

#endif

void MacOS::onCursorPos(double xpos, double ypos) {
  if (Boo::game == nullptr)
    return;
  // 通知引擎更新鼠标位置
  Boo::game->post([xpos, ypos](Boo::Game &game) mutable {
    game.updateMousePos(xpos, ypos);
  });
};
void MacOS::onMouseButton(int button, int action, int mods) {
  if (Boo::game == nullptr)
    return;
  // 通知引擎更新鼠标位置
  Boo::game->post([button, action, mods](Boo::Game &game) mutable {
    game.updateMouseState(button, action, mods);
  });
};
void MacOS::onKey(int key, int scancode, int action, int mods) {
  if (Boo::game == nullptr)
    return;
  // 通知引擎更新键盘状态
  Boo::game->post([key, scancode, action, mods](Boo::Game &game) mutable {
    game.updateKeyState(key, scancode, action, mods);
  });
}
void MacOS::onScroll(double xoffset, double yoffset) {
  if (Boo::game == nullptr)
    return;
  // 通知引擎更新滚动状态
  Boo::game->post([xoffset, yoffset](Boo::Game &game) mutable {
    game.updateScroll(xoffset, yoffset);
  });
}
void MacOS::loop() {
#if defined(BOO_PLATFORM_MACOS)
  while (!glfwWindowShouldClose(this->_glfwWindow)) {
    glfwPollEvents();
  }
#endif
}

const int MacOS::getLogicalWidth() { return this->_logicalWidth; }
const int MacOS::getLogicalHeight() { return this->_logicalHeight; }
const int MacOS::getPhysicalWidth() { return this->_physicalWidth; }
const int MacOS::getPhysicalHeight() { return this->_physicalHeight; }
void MacOS::destroy() {
#if defined(BOO_PLATFORM_MACOS)
  LOGI("[Boo:MacOS]::GLFW DESTROY");
  // BooGfx::GfxManager::getInstance()->destroySurface();
  // BooGfx::GfxManager::getInstance()->destroy();
  glfwDestroyWindow(this->_glfwWindow);
  this->_glfwWindow = nullptr; // 避免野指针
  glfwTerminate();
#endif
}
MacOS::~MacOS() {}
