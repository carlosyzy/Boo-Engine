
#include "windows.h"
#include "boo.h"
#include "core/game.h"
#include "libs/include/stb/stb_image.h"
#include "log.h"

Windows::Windows(WindowsConfig config) {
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
void Windows::_initGLFW() {
#if defined(BOO_PLATFORM_WINDOWS)
	this->_glfwWindow = nullptr;
	if (!glfwInit()) {
		return;
	}

	// glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // 窗口不可调整大小
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	// 透明窗口
	// const int C_GLFW_TRANSPARENT_FRAMEBUFFER = 131082;
	glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);

	// 创建窗口
	this->_glfwWindow = glfwCreateWindow(
		this->_logicalWidth, this->_logicalHeight, this->_title.c_str(), nullptr, nullptr);
	if (!this->_glfwWindow) {
		glfwTerminate();
		return;
	}
	//设置图标
	GLFWimage image;
	unsigned char* pixels = stbi_load(this->_icon.c_str(), &image.width, &image.height, nullptr, 4);
	if (pixels == nullptr) {
		// 处理加载失败的情况
		image.width = 0;
		image.height = 0;
		image.pixels = nullptr;
	}
	else {
		image.pixels = pixels;
	}
	GLFWimage icons[1] = { image };
	glfwSetWindowIcon(this->_glfwWindow, 1, icons);
	
	//GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	/*float xscale, yscale;
	glfwGetMonitorContentScale(monitor, &xscale, &yscale);*/
	// LOGI("[Windows]:Monitor scale: %f, %f", xscale, yscale);

	glfwSetWindowSizeLimits(this->_glfwWindow, this->_logicalWidth,
		this->_logicalHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);
	glfwSetWindowUserPointer(this->_glfwWindow, this);
	glfwSetCursorPosCallback(this->_glfwWindow, Windows::cursorPosCallback);
	glfwSetMouseButtonCallback(this->_glfwWindow, Windows::mouseButtonCallback);
	glfwSetKeyCallback(this->_glfwWindow, Windows::keyCallback);
	glfwSetWindowSizeCallback(this->_glfwWindow, Windows::windowSizeCallback);
	glfwSetScrollCallback(this->_glfwWindow, Windows::scrollCallback);
	glfwSetWindowCloseCallback(this->_glfwWindow, Windows::windowCloseCallback);
	glfwSetWindowIconifyCallback(this->_glfwWindow,
		Windows::windowIconifyCallback);
	glfwGetWindowSize(this->_glfwWindow, &this->_logicalWidth,
		&this->_logicalHeight);
	glfwGetFramebufferSize(this->_glfwWindow, &this->_physicalWidth,
		&this->_physicalHeight);
	float ratio = static_cast<float>(this->_physicalWidth) /
		static_cast<float>(this->_logicalWidth);
	ratio = ratio < 2.0f ? 2.0f : ratio;
	this->_physicalWidth = static_cast<int>(this->_logicalWidth * ratio);
	this->_physicalHeight = static_cast<int>(this->_logicalHeight * ratio);
	LOGI("[Boo:Windows]::GLFW initialized successfully");
#endif
}
void Windows::_initVulkan() {
#if defined(BOO_PLATFORM_WINDOWS)
	this->_vkGetInstanceProcAddr = nullptr;
	// 初始化 Vulkan
	HMODULE module = LoadLibraryA("vulkan-1.dll");
	if (module) {
		LOGI("[Boo:Windows]::Vulkan library loaded successfully");
		this->_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)(void (*)(
			void))GetProcAddress(module, "vkGetInstanceProcAddr");
	}
	else {
		LOGE("[Boo:Windows]::Vulkan initialization Fail");
		return;
	}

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
	createInfo.pApplicationInfo = &appInfo;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions =
		glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
	std::vector<const char*> extensions(glfwExtensions,
		glfwExtensions + glfwExtensionCount);
	extensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
	if (isVulkanValidationLayerEnabled) {
		extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME); // 添加调试扩展
	}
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

		std::vector<const char*> ValidationLayers = {
			"VK_LAYER_KHRONOS_validation" };
		createInfo.enabledLayerCount =
			static_cast<uint32_t>(ValidationLayers.size());
		createInfo.ppEnabledLayerNames = ValidationLayers.data();
		createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;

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
		LOGE("[Boo:Windows]::Failed to create Vulkan instance");
		return;
	}
	LOGI("[Boo:Windows]::Vulkan instance initialized successfully");
	result = glfwCreateWindowSurface(this->_vkinstance, this->_glfwWindow,
		nullptr, &this->_surface);
	if (result != VK_SUCCESS) {
		LOGE("[Boo:Windows]::Failed to create GLFW surface %d", int(result));
		return;
	}
	LOGI("[Boo:Windows]::GLFW surface initialized successfully");
#endif
}
PFN_vkGetInstanceProcAddr Windows::getGetInstanceProcAddr() {
	return this->_vkGetInstanceProcAddr;
}
VkInstance Windows::getVkInstance() { return this->_vkinstance; }
void Windows::setVKSurfaceKHR() {
	if (Boo::game == nullptr || this->_surface == VK_NULL_HANDLE) {
		return;
	}
	VkSurfaceKHR surface = this->_surface;
	int logicalWidth = this->_logicalWidth;
	int logicalHeight = this->_logicalHeight;
	int physicalWidth = this->_physicalWidth;
	int physicalHeight = this->_physicalHeight;

	Boo::game->post([surface, logicalWidth, logicalHeight, physicalWidth,
		physicalHeight](Boo::Game& game) mutable {
			game.setVKSurfaceKHR(surface, logicalWidth, logicalHeight, physicalWidth,
				physicalHeight);
		});
}

void Windows::_initAssetsRoot() {
#if defined(BOO_PLATFORM_WINDOWS)
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8); // 也设置输入编码为 UTF-8，保持统一
	char exePath[MAX_PATH];
	GetModuleFileNameA(NULL, exePath, MAX_PATH);
	this->_assetsRoot = std::filesystem::path(exePath).parent_path().string();
#endif
}
const std::string& Windows::getAssetsRoot() { return this->_assetsRoot; }
void Windows::_initLocalCaches() {
	this->_localCacheRoot = "";
#if defined(BOO_PLATFORM_WINDOWS)
	namespace fs = std::filesystem;
	const char* localAppData = std::getenv("LOCALAPPDATA");
	if (!localAppData) {
		LOGW("[Boo:Windows]::LOCALAPPDATA not set");
		return;
	}

	// 1. 拼目录：LOCALAPPDATA/BooEngine/<gameName>
	fs::path dir = fs::path(localAppData);
	this->_localCacheRoot = dir.string();
#endif
}
const std::string& Windows::getLocalCacheRoot() {
	return this->_localCacheRoot;
}

#if defined(BOO_PLATFORM_WINDOWS)
GLFWwindow* Windows::getGLFWWindow() { return this->_glfwWindow; }
void Windows::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) {
		return;
	}
	manager->onCursorPos(xpos, ypos);
}
void Windows::mouseButtonCallback(GLFWwindow* window, int button, int action,
	int mods) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) {
		return;
	}
	manager->onMouseButton(button, action, mods);
}
void Windows::windowSizeCallback(GLFWwindow* window, int width, int height) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) // 检查非空
	{
		return;
	}
	manager->onWindowSize();
};
void Windows::windowIconifyCallback(GLFWwindow* window, int iconified) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) // 检查非空
	{
		return;
	}
	manager->onWindowIconify(iconified);
}
void Windows::keyCallback(GLFWwindow* window, int key, int scancode, int action,
	int mods) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) // 检查非空
	{
		return;
	}
	manager->onKey(key, scancode, action, mods);
}
void Windows::scrollCallback(GLFWwindow* window, double xoffset,
	double yoffset) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) // 检查非空
	{
		return;
	}
	manager->onScroll(xoffset, yoffset);
}
void Windows::windowCloseCallback(GLFWwindow* window) {
	void* userPointer = glfwGetWindowUserPointer(window);
	if (userPointer == nullptr) {
		return;
	}
	Windows* manager = static_cast<Windows*>(userPointer);
	if (manager == nullptr) // 检查非空
	{
		return;
	}
	manager->onWindowClose();
}
void Windows::onWindowSize() {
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
		physicalHeight](Boo::Game& game) mutable {
			game.resize(logicalWidth, logicalHeight, physicalWidth, physicalHeight);
		});
};
void Windows::onWindowClose() {
	if (Boo::game == nullptr) {
		return;
	}
	LOGI("[Boo:Windows]::GLFW BTN CLOSE");
	auto done = std::make_shared<std::promise<void>>();
	auto fut = done->get_future();
	Boo::game->post([done](Boo::Game& game) mutable {
		game.destroyVKSurfaceKHR();
		done->set_value();
		});
	fut.get();
}
void Windows::onWindowIconify(int iconified) {
	if (Boo::game == nullptr) {
		return;
	}
	if (iconified == GLFW_TRUE) {
		// 窗口被最小化：可以暂停渲染、降低 CPU 占用
		LOGI("[Boo:Windows]::GLFW BTN MINIFY");
		this->_logicalWidth = 0;
		this->_logicalHeight = 0;
		this->_physicalWidth = 0;
		this->_physicalHeight = 0;
		auto done = std::make_shared<std::promise<void>>();
		auto fut = done->get_future();
		Boo::game->post([done](Boo::Game& game) mutable {
			game.windowMinify();
			done->set_value();
			});
		fut.get();

	}
	else {
		// 窗口被恢复：可以恢复渲染
		LOGI("[Boo:Windows]::GLFW BTN RESTORE");
		glfwGetWindowSize(this->_glfwWindow, &this->_logicalWidth,
			&this->_logicalHeight);
		glfwGetFramebufferSize(this->_glfwWindow, &this->_physicalWidth,
			&this->_physicalHeight);
		float ratio = static_cast<float>(this->_physicalWidth) /
			static_cast<float>(this->_logicalWidth);
		ratio = ratio < 2.0f ? 2.0f : ratio;
		this->_physicalWidth = static_cast<int>(this->_logicalWidth * ratio);
		this->_physicalHeight = static_cast<int>(this->_logicalHeight * ratio);
		LOGI("[Boo:Windows]::Window size: %d, %d", this->_logicalWidth,
			this->_logicalHeight);
		LOGI("[Boo:Windows]::Framebuffer size: %d, %d", this->_physicalWidth,
			this->_physicalHeight);
		if (Boo::game == nullptr) {
			return;
		}
		int logicalWidth = this->_logicalWidth;
		int logicalHeight = this->_logicalHeight;
		int physicalWidth = this->_physicalWidth;
		int physicalHeight = this->_physicalHeight;

		Boo::game->post([logicalWidth, logicalHeight, physicalWidth,
			physicalHeight](Boo::Game& game) mutable {
				game.resize(logicalWidth, logicalHeight, physicalWidth, physicalHeight);
				game.windowRestore();
			});
	}
}
#endif

void Windows::onCursorPos(double xpos, double ypos) {
	if (Boo::game == nullptr)
		return;
	// 通知引擎更新鼠标位置
	Boo::game->post([xpos, ypos](Boo::Game& game) mutable {
		game.updateMousePos(xpos, ypos);
		});
};
void Windows::onMouseButton(int button, int action, int mods) {
	if (Boo::game == nullptr)
		return;
	// 通知引擎更新鼠标位置
	Boo::game->post([button, action, mods](Boo::Game& game) mutable {
		game.updateMouseState(button, action, mods);
		});
};
void Windows::onKey(int key, int scancode, int action, int mods) {
	if (Boo::game == nullptr)
		return;
	// 通知引擎更新键盘状态
	Boo::game->post([key, scancode, action, mods](Boo::Game& game) mutable {
		game.updateKeyState(key, scancode, action, mods);
		});
}
void Windows::onScroll(double xoffset, double yoffset) {
	if (Boo::game == nullptr)
		return;
	// 通知引擎更新滚动状态
	Boo::game->post([xoffset, yoffset](Boo::Game& game) mutable {
		game.updateScroll(xoffset, yoffset);
		});
}
void Windows::loop() {
#if defined(BOO_PLATFORM_WINDOWS)
	while (!glfwWindowShouldClose(this->_glfwWindow)) {
		glfwPollEvents();
	}
#endif
}

const int Windows::getLogicalWidth() const { return this->_logicalWidth; }
const int Windows::getLogicalHeight() const { return this->_logicalHeight; }
const int Windows::getPhysicalWidth() const { return this->_physicalWidth; }
const int Windows::getPhysicalHeight() const { return this->_physicalHeight; }

// // void Windows::close()
// // {
// // #if defined(BOO_PLATFORM_WINDOWS)
// //     // LOGI("[Windows]:CLOSE");
// //     if (!glfwWindowShouldClose(this->_glfwWindow) && this->_glfwWindow !=
// nullptr)
// //     {
// //         // LOGI("[Windows]:GLFW CLOSE");
// //         glfwSetWindowShouldClose(this->_glfwWindow, true);
// //     }
// // #endif
// // }
// void Windows::tick()
// {
// #if defined(BOO_PLATFORM_WINDOWS)
//     glfwPollEvents();
// #endif
// }
// std::string Windows::getAssetsRoot()
// {
//     return this->_assetsRoot;
// }
// std::vector<std::string> Windows::getAssetPathFiles(const std::string &path)
// {
//     std::filesystem::path rootPath(this->_assetsRoot);
//     std::filesystem::path fullPath = (rootPath / path);
//     std::vector<std::string> assetFiles;
//     if (!std::filesystem::exists(fullPath) ||
//     !std::filesystem::is_directory(fullPath))
//     {
//         return assetFiles;
//     }
//     try
//     {
//         for (const auto &entry :
//         std::filesystem::directory_iterator(fullPath))
//         {
//             // 只添加文件，排除目录
//             if (std::filesystem::is_regular_file(entry.status()))
//             {
//                 std::filesystem::path relativePath =
//                 std::filesystem::relative(entry.path(), rootPath);
//                 assetFiles.push_back(relativePath.generic_string());
//             }
//         }
//     }
//     catch (const std::filesystem::filesystem_error &)
//     {
//         return {};
//     }

//     return assetFiles;
// }
// void Windows::loadImage(const std::string &path, std::vector<uint8_t>
// &pixels, int &width, int &height, int &channels)
// {
//     width = 0;
//     height = 0;
//     channels = 0;
//     std::filesystem::path fullPath =
//     (std::filesystem::path(this->_assetsRoot) / path).generic_string(); if
//     (!std::filesystem::exists(fullPath))
//     {
//         LOGW("[Windows]:Asset image file not found (path: %s)",
//         fullPath.string().c_str()); return;
//     }
//     const void *_pixels = stbi_load(fullPath.string().c_str(), &width,
//     &height, &channels, STBI_rgb_alpha); if (_pixels == nullptr)
//     {
//         LOGW("[Windows]:Failed to load texture asset (path: %s)",
//         fullPath.string().c_str()); return;
//     }
//     channels = STBI_rgb_alpha;
//     pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels),
//     static_cast<const uint8_t *>(_pixels) + (width * height * channels));
//     stbi_image_free((void *)_pixels);
// }
// void Windows::loadText(const std::string &path, std::string &text)
// {
//     text = "";
//     std::filesystem::path fullPath =
//     (std::filesystem::path(this->_assetsRoot) / path).generic_string(); if
//     (!std::filesystem::exists(fullPath))
//     {
//         LOGW("[Windows]:Asset text file not found (path: %s)",
//         fullPath.c_str()); return;
//     }
//     std::ifstream file(fullPath, std::ios::binary | std::ios::ate);
//     if (!file.is_open())
//     {
//         LOGW("[Windows]:Failed to open file (path: %s)", fullPath.c_str());
//         return;
//     }
//     size_t fileSize = static_cast<size_t>(file.tellg());
//     text.resize(fileSize);
//     file.seekg(0);
//     file.read((char *)text.data(), fileSize);
//     file.close();
// }
// void Windows::loadBinary(const std::string &path, std::vector<uint8_t>
// &bytes)
// {
//     bytes.clear();
//     std::filesystem::path fullPath =
//     (std::filesystem::path(this->_assetsRoot) / path).generic_string(); if
//     (!std::filesystem::exists(fullPath))
//     {
//         LOGW("[Windows]:Asset binary file not found (path: %s)",
//         fullPath.c_str()); return;
//     }
//     std::ifstream file(fullPath.string().c_str(), std::ios::binary |
//     std::ios::ate); if (!file || !file.is_open())
//     {
//         LOGW("[Windows]:Failed to open file (path: %s)", fullPath.c_str());
//         return;
//     }
//     size_t fileSize = static_cast<size_t>(file.tellg());
//     bytes.resize(fileSize);
//     file.seekg(0);
//     file.read((char *)bytes.data(), fileSize);
//     file.close();
// }
// void Windows::getLocalCache(std::string &path, std::string &cache)
// {
//     namespace fs = std::filesystem;
//     path.clear();
//     cache.clear();

//     const char *localAppData = std::getenv("LOCALAPPDATA");
//     if (!localAppData)
//     {
//         LOGW("[Windows]:LOCALAPPDATA not set");
//         return;
//     }

//     // 1. 拼目录：LOCALAPPDATA/BooEngine/<gameName>
//     fs::path dir = fs::path(localAppData) / "BooEngine" /
//     Boo::game->getName();

//     std::error_code ec;
//     fs::create_directories(dir, ec);
//     if (ec)
//     {
//         LOGW("[Windows]:Create local cache directory failed: %s",
//         ec.message().c_str()); return;
//     }

//     fs::path filePath = dir / "local-cache.bin";
//     // 2. 尝试读取已有文件
//     bool needRecreate = true; // 默认需要重建（文件不存在 / 读取失败）
//     if (fs::exists(filePath, ec) && !ec)
//     {
//         std::ifstream file(filePath, std::ios::binary | std::ios::ate);
//         if (file.is_open())
//         {
//             std::streamoff size = file.tellg();
//             if (size > 0)
//             {
//                 cache.resize(static_cast<size_t>(size));
//                 file.seekg(0, std::ios::beg);
//                 file.read(cache.data(), size);
//                 if (file.gcount() == size && file.good())
//                 {
//                     file.close();
//                     path = filePath.string();
//                     return; // 读取成功，直接返回
//                 }
//                 LOGW("[Windows]:Read local cache failed (short read),
//                 recreating"); cache.clear();
//             }
//             else if (size == 0)
//             {
//                 // 空文件视为异常内容，重建并写入 "{}"
//                 LOGW("[Windows]:Local cache is empty, recreating");
//             }
//             else
//             {
//                 LOGW("[Windows]:tellg failed on local cache, recreating");
//             }
//             file.close();
//         }
//         else
//         {
//             LOGW("[Windows]:Open local cache failed, recreating");
//         }
//     }
//     // 3. 异常：删除旧文件（如果存在）
//     if (needRecreate && fs::exists(filePath, ec) && !ec)
//     {
//         std::error_code rmEc;
//         fs::remove(filePath, rmEc);
//         if (rmEc)
//         {
//             LOGW("[Windows]:Remove broken local cache failed: %s",
//             rmEc.message().c_str());
//             // 删不掉也没关系，下面 trunc 会覆盖
//         }
//     }
//     // 4. 重建并写入 "{}"
//     {
//         std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//         if (!out.is_open())
//         {
//             LOGW("[Windows]:Create local cache file failed: %s",
//             filePath.string().c_str()); return;
//         }
//         const char kEmptyJson[] = "{}";
//         out.write(kEmptyJson, sizeof(kEmptyJson) - 1); // 不写结尾 '\0'
//         if (!out.good())
//         {
//             LOGW("[Windows]:Write empty json to local cache failed: %s",
//             filePath.string().c_str()); return;
//         }
//         out.close();
//     }

//     path = filePath.string();
//     cache = "{}"; // 本次调用也返回 "{}"，与磁盘内容一致
// }
// void Windows::updateLocalCache(std::string cache)
// {
//     if (cache.empty())
//     {
//         LOGW("[Windows]:updateLocalCache: cache is empty");
//         return;
//     }
//     LOGI("[Windows]:updateLocalCache: cache  = %s", cache.c_str());
//     namespace fs = std::filesystem;
//     const char *localAppData = std::getenv("LOCALAPPDATA");
//     if (!localAppData)
//     {
//         LOGW("[Windows]:LOCALAPPDATA not set");
//         return;
//     }
//     // 1. 拼目录：LOCALAPPDATA/BooEngine/<gameName>
//     fs::path dir = fs::path(localAppData) / "BooEngine" /
//     Boo::game->getName(); std::error_code ec; fs::create_directories(dir,
//     ec); if (ec)
//     {
//         LOGW("[Windows]:Create local cache directory failed: %s",
//         ec.message().c_str()); return;
//     }
//     fs::path filePath = dir / "local-cache.bin";
//     // 2. 打开文件：存在 -> 截断清空；不存在 -> 新建
//     std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//     if (!out.is_open())
//     {
//         LOGW("[Windows]:Open local cache file for write failed: %s",
//              filePath.string().c_str());
//         return;
//     }

//     // 3. 写入全部内容（二进制安全，cache 可含 '\0'）
//     out.write(cache.data(), static_cast<std::streamsize>(cache.size()));
//     if (!out.good())
//     {
//         LOGW("[Windows]:Write local cache failed: %s",
//              filePath.string().c_str());
//         // 写失败：尽量不留半截文件，删掉
//         out.close();
//         std::error_code rmEc;
//         fs::remove(filePath, rmEc);
//         return;
//     }
//     out.close();
//     if (!out.good())
//     {
//         LOGW("[Windows]:Flush/close local cache failed: %s",
//              filePath.string().c_str());
//         return;
//     }
// }
void Windows::destroy() {
#if defined(BOO_PLATFORM_WINDOWS)
	glfwDestroyWindow(this->_glfwWindow);
	this->_glfwWindow = nullptr; // 避免野指针
	glfwTerminate();
#endif
}

Windows::~Windows() {}
