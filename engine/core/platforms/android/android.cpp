#include "android.h"
#include "boo.h"
#include "log.h"
#include "libs/include/stb/stb_image.h"
#include "core/game.h"
#if defined(BOO_PLATFORM_ANDROID)
Android::Android(AAssetManager *androidAssetsManager, std::string localCacheRoot)
{
    this->_androidAssetsManager = androidAssetsManager;
    this->_localCacheRoot = localCacheRoot;
    this->_nativeWindow = nullptr;
    this->_width = 0;
    this->_height = 0;
    this->_initVulkan();
}
#endif
void Android::_initVulkan()
{
    LOGI("[Boo:Android]::Android init vulkan");
#if defined(BOO_PLATFORM_ANDROID)
    this->_vkGetInstanceProcAddr = nullptr;
    void *module = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    if (!module)
        module = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    LOGI("[Boo:Android]::Initializing Vulkan");
    if (module != nullptr)
    {
        LOGI("[Boo:Android]::Vulkan library loaded successfully");
        this->_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)dlsym(module, "vkGetInstanceProcAddr");
    }
    else
    {
        LOGE("[Boo:Android]::Vulkan initialization Fail");
        return;
    }
    if (this->_vkGetInstanceProcAddr == nullptr)
    {
        return;
    }
    bool isVulkanValidationLayerEnabled = false;
	PFN_vkCreateInstance vkCreateInstance = (PFN_vkCreateInstance)this->_vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkCreateInstance");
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
    createInfo.flags = 0;
	createInfo.pApplicationInfo = &appInfo;

    uint32_t glfwExtensionCount = 0;
    const char **glfwExtensions;
    std::vector<const char *> extensions(glfwExtensions,glfwExtensions + glfwExtensionCount);
	extensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
    // VK_KHR_ANDROID_SURFACE_EXTENSION_NAME 是一个 Vulkan 实例扩展，它的核心作用是将 Android 的原生窗口（ANativeWindow）转换成 Vulkan 可以使用的抽象窗口表面（VkSurfaceKHR）
    extensions.push_back(VK_KHR_ANDROID_SURFACE_EXTENSION_NAME); // windows renderdoc 报错
    extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);         // windows renderdoc 报错

    if (isVulkanValidationLayerEnabled) {
		extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME); // 添加调试扩展
	}
	createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
	createInfo.ppEnabledExtensionNames = extensions.data();

	createInfo.enabledLayerCount = 0;
	createInfo.pNext = nullptr;
	if (isVulkanValidationLayerEnabled)
	{
		VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
		debugCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
		debugCreateInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
		debugCreateInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
		debugCreateInfo.pfnUserCallback = this->debugCallback;

		std::vector<const char*> ValidationLayers = { "VK_LAYER_KHRONOS_validation" };
		createInfo.enabledLayerCount = static_cast<uint32_t>(ValidationLayers.size());
		createInfo.ppEnabledLayerNames = ValidationLayers.data();
		createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&debugCreateInfo;



		VkDebugUtilsMessengerCreateInfoEXT createInfo;
		createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
		createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
		createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
		createInfo.pfnUserCallback = this->debugCallback;
		auto func = (PFN_vkCreateDebugUtilsMessengerEXT)this->_vkGetInstanceProcAddr(this->_vkinstance, "vkCreateDebugUtilsMessengerEXT");
		if (func != nullptr)
		{
			func(this->_vkinstance, &createInfo, nullptr, &this->_debugMessenger);
		}

	}
	VkResult result = vkCreateInstance(&createInfo, nullptr, &this->_vkinstance);
	if (result != VK_SUCCESS)
	{
		LOGE("[Boo:Android]::Failed to create Vulkan instance");
		return;
	}
	LOGI("[Boo:Android]::Vulkan instance initialized successfully");
#endif
}
#if defined(BOO_PLATFORM_ANDROID)
void Android::setANativeWindow(ANativeWindow *g_nativeWindow)
{
    this->_nativeWindow = g_nativeWindow;
    this->_width = ANativeWindow_getWidth(g_nativeWindow);
    this->_height = ANativeWindow_getHeight(g_nativeWindow);
    LOGI("[Boo:Android]::Vulkan setANativeWindow width:%d,height:%d", this->_width, this->_height);
    if(this->_vkinstance==VK_NULL_HANDLE){
        LOGE("[Boo:Android]::Vulkan instance is null");
        return;
    }
    VkAndroidSurfaceCreateInfoKHR surfaceInfo = {};
    surfaceInfo.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    surfaceInfo.window = this->_nativeWindow; // 传入ANativeWindow
    surfaceInfo.flags = 0;
    surfaceInfo.pNext = nullptr;
    PFN_vkCreateAndroidSurfaceKHR vkCreateAndroidSurfaceKHR = (PFN_vkCreateAndroidSurfaceKHR)this->_vkGetInstanceProcAddr(this->_vkinstance, "vkCreateAndroidSurfaceKHR");
    VkResult result = vkCreateAndroidSurfaceKHR(this->_vkinstance, &surfaceInfo, nullptr, &this->_surface);
    if (result != VK_SUCCESS)
    {
        LOGE("[Boo:Android]::Failed to create android surface");
        return;
    }
    if (Boo::game == nullptr) {
        return;
    }
    VkSurfaceKHR surface = this->_surface;
    int width = this->_width;
    int height = this->_height;
    Boo::game->post([surface, width, height](Boo::Game& game) mutable {
        game.setVKSurfaceKHR(surface, width, height, width, height);
        });

}
void Android::destroyANativeWindow()
{
    LOGI("[Boo:Android]::Vulkan  destroyANativeWindow");
    if (Boo::game == nullptr) {
        return;
    }
    auto done = std::make_shared<std::promise<void>>();
    auto fut = done->get_future();
    Boo::game->post([done](Boo::Game& game) mutable {
        game.destroyVKSurfaceKHR();
        done->set_value();
        });
    fut.get();
    this->_surface = VK_NULL_HANDLE;
    this->_nativeWindow = nullptr;
    this->_width = 0;
    this->_height = 0;
}
AAssetManager* Android::getAndroidAssetsManager() {
    return this->_androidAssetsManager;
}
#endif
PFN_vkGetInstanceProcAddr Android::getGetInstanceProcAddr()
{
	return this->_vkGetInstanceProcAddr;
}
 VkInstance Android::getVkInstance()
{
	return this->_vkinstance;
}

const std::string& Android::getLocalCacheRoot()
{
	return this->_localCacheRoot;
}

void Android::updateSize()
{
#if defined(BOO_PLATFORM_ANDROID)
    if (this->_nativeWindow)
    {
        this->_width = ANativeWindow_getWidth(this->_nativeWindow);
        this->_height = ANativeWindow_getHeight(this->_nativeWindow);
    }
    if (Boo::game == nullptr) {
        return;
    }
    int width = this->_width;
    int height = this->_height;
    Boo::game->post([width, height](Boo::Game& game) mutable {
        game.resize( width, height, width, height);
    });
#endif
}
void Android::onTouch(int action, float x, float y)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新鼠标位置
    Boo::game->post([action, x, y](Boo::Game& game) mutable {
        game.updateTouch(action, x, y);
    });
}
void Android::tick()
{
}
Android::~Android()
{
}










//std::vector<std::string> Android::getAssetPathFiles(const std::string &assetPath)
//{
//    std::vector<std::string> assetFiles;
//    std::string path = "assets/" + assetPath;
//#if defined(BOO_PLATFORM_ANDROID)
//    // 确保路径格式正确（不以 '/' 开头，也不以 '/' 结尾）
//    if (!path.empty() && path.front() == '/')
//    {
//        path.erase(0, 1);
//    }
//    if (!path.empty() && path.back() == '/')
//    {
//        path.pop_back();
//    }
//
//    AAssetDir *assetDir = AAssetManager_openDir(this->_androidAssetsManager, path.c_str());
//    if (!assetDir)
//    {
//        LOGE("[Boo:Android]::Failed to open asset directory: %s", assetPath.c_str());
//        return assetFiles;
//    }
//    // 循环读取所有文件
//    const char *filename = nullptr;
//    while ((filename = AAssetDir_getNextFileName(assetDir)) != nullptr)
//    {
//        // 跳过隐藏文件和目录（Android 中 "." 和 ".."）
//        if (filename[0] == '.')
//        {
//            continue;
//        }
//        assetFiles.emplace_back(filename);
//    }
//
//    AAssetDir_close(assetDir);
//
//    // 检查是否真的读取到了文件（可选）
//    if (assetFiles.empty())
//    {
//        LOGW("[Boo:Android]::Asset directory is empty or not accessible: %s", assetPath.c_str());
//    }
//#endif
//    return assetFiles;
//}
//
//void Android::loadImage(const std::string &assetPath, std::vector<uint8_t> &pixels, int &width, int &height, int &channels)
//{
//    width = 0;
//    height = 0;
//    channels = 0;
//    std::vector<uint8_t> buffer;
//    this->loadBinary(assetPath, buffer);
//    if (buffer.empty())
//    {
//        return;
//    }
//    // 从内存加载图片
//    unsigned char *_pixels = stbi_load_from_memory(
//        buffer.data(),
//        static_cast<int>(buffer.size()),
//        &width, &height, &channels,
//        STBI_rgb_alpha // 强制转换为 RGBA
//    );
//    if (!_pixels)
//    {
//        LOGE("[Boo:Android]::Failed to load texture with stb_image: %s (error: %s)",
//             assetPath.c_str(), stbi_failure_reason());
//        return;
//    }
//    std::string name = std::filesystem::path(assetPath).stem().string();
//    // 3. 创建纹理数据
//    channels = 4; // STBI_rgb_alpha 强制为 4 通道
//    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels), static_cast<const uint8_t *>(_pixels) + (width * height * channels));
//    // 4. 释放 stb_image 内存
//    stbi_image_free(_pixels);
//}
//void Android::loadText(const std::string &assetPath, std::string &text)
//{
//    text = "";
//    std::string path = "assets/" + assetPath;
//#if defined(BOO_PLATFORM_ANDROID)
//    // 打开 asset 文件
//    AAsset *asset = AAssetManager_open(this->_androidAssetsManager, path.c_str(), AASSET_MODE_BUFFER);
//    if (!asset)
//    {
//        LOGE("[Boo:Android]::Failed to open asset: %s", assetPath.c_str());
//        return;
//    }
//    // 获取文件大小
//    off_t fileSize = AAsset_getLength(asset);
//    if (fileSize <= 0)
//    {
//        LOGE("[Boo:Android]::Asset file size is zero: %s", assetPath.c_str());
//        AAsset_close(asset);
//        return;
//    }
//    // 读取文件内容到字符串
//    text.resize(fileSize);
//    int bytesRead = AAsset_read(asset, &text[0], fileSize);
//    AAsset_close(asset);
//    if (bytesRead != fileSize)
//    {
//        LOGE("[Boo:Android]::Failed to read entire asset: %s (read %d of %lld bytes)", assetPath.c_str(), bytesRead, (long long)fileSize);
//        return;
//    }
//#endif
//}
//void Android::loadBinary(const std::string &assetPath, std::vector<uint8_t> &data)
//{
//    data.clear();
//    std::string path = "assets/" + assetPath;
//#if defined(BOO_PLATFORM_ANDROID)
//    // 打开 asset 文件
//    AAsset *asset = AAssetManager_open(this->_androidAssetsManager, path.c_str(), AASSET_MODE_BUFFER);
//    if (!asset)
//    {
//        LOGE("[Boo:Android]::Failed to open asset: %s", assetPath.c_str());
//        return;
//    }
//    // 获取文件大小
//    off_t fileSize = AAsset_getLength(asset);
//    if (fileSize <= 0)
//    {
//        LOGE("[Boo:Android]::Asset file size is zero: %s", assetPath.c_str());
//        AAsset_close(asset);
//        return;
//    }
//    // 读取文件内容
//    data.resize(fileSize);
//    int bytesRead = AAsset_read(asset, data.data(), fileSize);
//    AAsset_close(asset);
//    if (bytesRead != fileSize)
//    {
//        LOGE("[Boo:Android]::Failed to read entire asset: %s (read %d of %lld bytes)", assetPath.c_str(), bytesRead, (long long)fileSize);
//        return;
//    }
//#endif
//}
//void Android::getLocalCache(std::string &path, std::string &cache)
//{
//    namespace fs = std::filesystem;
//    path.clear();
//    cache.clear();
//    if (this->_localFilesPath.empty())
//    {
//        LOGW("[Boo:Android]::Local files path is empty");
//        return;
//    }
//    fs::path dir = fs::path(this->_localFilesPath) / "BooEngine" / Boo::game->getName();
//    std::error_code ec;
//    fs::create_directories(dir, ec);
//    if (ec)
//    {
//        LOGW("[Boo:Android]::Create local cache directory failed: %s", ec.message().c_str());
//        return;
//    }
//    fs::path filePath = dir / "local-cache.bin";
//    if (fs::exists(filePath, ec) && !ec)
//    {
//        std::ifstream file(filePath, std::ios::binary | std::ios::ate);
//        if (file.is_open())
//        {
//            std::streamoff size = file.tellg();
//            if (size > 0)
//            {
//                cache.resize(static_cast<size_t>(size));
//                file.seekg(0, std::ios::beg);
//                file.read(cache.data(), static_cast<std::streamsize>(size));
//                if (file.gcount() == size && file.good())
//                {
//                    file.close();
//                    path = filePath.string();
//                    return; // 读取成功
//                }
//                LOGW("[Boo:Android]::Read local cache failed (short read), recreating");
//                cache.clear();
//            }
//            else if (size == 0)
//            {
//                LOGW("[Boo:Android]::Local cache is empty, recreating");
//            }
//            else
//            {
//                LOGW("[Boo:Android]::tellg failed, recreating");
//            }
//            file.close();
//        }
//        else
//        {
//            LOGW("[Boo:Android]::Open local cache failed, recreating");
//        }
//        // 异常文件 -> 删除
//        std::error_code rmEc;
//        fs::remove(filePath, rmEc);
//    }
//    // 重建并写 "{}"
//    {
//        std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//        if (!out.is_open())
//        {
//            LOGW("[Boo:Android]::Create local cache file failed: %s", filePath.string().c_str());
//            return;
//        }
//        out.write("{}", 2);
//        if (!out.good())
//        {
//            LOGW("[Boo:Android]::Write empty json failed: %s", filePath.string().c_str());
//            return;
//        }
//        out.close();
//    }
//    path = filePath.string();
//    cache = "{}"; // 本次调用也返回 "{}"，与磁盘内容一致
//}
//void Android::updateLocalCache(std::string cache)
//{
//    if (cache.empty())
//    {
//        LOGW("[Boo:Android]::updateLocalCache: cache is empty");
//        return;
//    }
//    LOGI("[Boo:Android]::updateLocalCache: cache  = %s", cache.c_str());
//    namespace fs = std::filesystem;
//    fs::path dir = fs::path(this->_localFilesPath) / "BooEngine" / Boo::game->getName();
//    std::error_code ec;
//    fs::create_directories(dir, ec);
//    if (ec)
//    {
//        LOGW("[Boo:Android]::Create local cache directory failed: %s", ec.message().c_str());
//        return;
//    }
//    fs::path filePath = dir / "local-cache.bin";
//    // 2. 打开文件：存在 -> 截断清空；不存在 -> 新建
//    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//    if (!out.is_open())
//    {
//        LOGW("[Boo:Android]::Open local cache file for write failed: %s",
//             filePath.string().c_str());
//        return;
//    }
//    // 3. 写入全部内容（二进制安全，content 可含 '\0'）
//    out.write(cache.data(), static_cast<std::streamsize>(cache.size()));
//    if (!out.good())
//    {
//        LOGW("[Boo:Android]::Write local cache failed: %s",
//             filePath.string().c_str());
//        // 写失败：尽量不留半截文件，删掉
//        out.close();
//        std::error_code rmEc;
//        fs::remove(filePath, rmEc);
//        return;
//    }
//    out.close();
//    if (!out.good())
//    {
//        LOGW("[Boo:Android]::Flush/close local cache failed: %s",
//             filePath.string().c_str());
//        return;
//    }
//}
