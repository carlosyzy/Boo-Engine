#include "harmonyos.h"
#include "boo.h"
#include "log.h"
#include "libs/include/stb/stb_image.h"
#include "core/game.h"
#if defined(BOO_PLATFORM_HARMONYOS)
HarmonyOS::HarmonyOS(NativeResourceManager *mNativeResMgr, std::string localFilesPath)
{
    LOGI("[Boo:HarmonyOS]::Initializing HarmonyOS");
    this->_nativeWindow = nullptr;
    this->_nativeResMgr = mNativeResMgr;
    this->_localFilesPath = localFilesPath;
    this->_width = 0;
    this->_height = 0;
    this->_initVulkan();
}
#endif

void HarmonyOS::_initVulkan()
{
#if defined(BOO_PLATFORM_HARMONYOS)
    this->_vkGetInstanceProcAddr = nullptr;
    void *module = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
    if (!module)
    {
        module = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    }
    LOGI("[Boo:HarmonyOS]::Initializing Vulkan");
    if (module != nullptr)
    {
        LOGI("[Boo:HarmonyOS]::Vulkan library loaded successfully");
        this->_vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)dlsym(module, "vkGetInstanceProcAddr");
    }
    else
    {
        LOGE("[Boo:HarmonyOS]::Vulkan initialization Fail");
        return;
    }
    if (this->_vkGetInstanceProcAddr == nullptr)
    {
        return;
    }
    LOGI("[Boo:HarmonyOS]::Vulkan initialization complete");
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
    // HarmonyOS 和其他平台不需要此标识
    extensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
    extensions.push_back(VK_OHOS_SURFACE_EXTENSION_NAME);
    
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
#if defined(BOO_PLATFORM_HARMONYOS)
void HarmonyOS::setANativeWindow(OHNativeWindow *g_nativeWindow)
{
    this->_nativeWindow = g_nativeWindow;
    OH_NativeWindow_NativeWindowHandleOpt(this->_nativeWindow, GET_BUFFER_GEOMETRY, &this->_height, &this->_width);
    LOGI("[Boo:HarmonyOS]::Vulkan setANativeWindow width:%d,height:%d", this->_width, this->_height);
    if(this->_vkinstance==VK_NULL_HANDLE){
        LOGE("[Boo:HarmonyOS]::Vulkan instance is null");
        return;
    }
    VkSurfaceCreateInfoOHOS surfaceInfo = {};
    surfaceInfo.sType = VK_STRUCTURE_TYPE_OH_SURFACE_CREATE_INFO_OHOS;
    surfaceInfo.window = this->_nativeWindow; // 传入ANativeWindow
    surfaceInfo.flags = 0;
    surfaceInfo.pNext = nullptr;
    PFN_vkCreateSurfaceOHOS vkCreateSurfaceOHOS = (PFN_vkCreateSurfaceOHOS)this->_vkGetInstanceProcAddr(this->_vkinstance, "vkCreateSurfaceOHOS");
    VkResult result = vkCreateSurfaceOHOS(this->_vkinstance, &surfaceInfo, nullptr, &this->_surface);
    if (result != VK_SUCCESS)
    {
        LOGE("[Boo:HarmonyOS]::Failed to create android surface");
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
void HarmonyOS::destroyANativeWindow()
{
    LOGI("[Boo:HarmonyOS]::Vulkan  destroyANativeWindow");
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
NativeResourceManager * HarmonyOS::getOHResourceManager(){
    return this->_nativeResMgr;
}
#endif

PFN_vkGetInstanceProcAddr HarmonyOS::getGetInstanceProcAddr()
{
	return this->_vkGetInstanceProcAddr;
}
 VkInstance HarmonyOS::getVkInstance()
{
	return this->_vkinstance;
}
const std::string& HarmonyOS::getLocalCacheRoot()
{
	return this->_localFilesPath;
}
void HarmonyOS::updateSize()
{
#if defined(BOO_PLATFORM_HARMONYOS)
    if (this->_nativeWindow)
    {
        OH_NativeWindow_NativeWindowHandleOpt(this->_nativeWindow, GET_BUFFER_GEOMETRY, &this->_height, &this->_width);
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
void HarmonyOS::onTouch(int action, float x, float y)
{
    if (Boo::game == nullptr)
        return;
    // 通知引擎更新鼠标位置
    Boo::game->post([action, x, y](Boo::Game& game) mutable {
        game.updateTouch(action, x, y);
    });
}
void HarmonyOS::tick() {
   
}
HarmonyOS::~HarmonyOS()
{
}




//
//std::vector<std::string> HarmonyOS::getAssetPathFiles(const std::string &assetPath)
//{
//    std::vector<std::string> assetFiles;
//    std::string path = "assets/" + assetPath;
//#if defined(BOO_PLATFORM_HARMONYOS)
//        // 1. 打开目录，而不是文件
//        // 注意：参数 path 是相对于 rawfile 根目录的路径，空字符串表示根目录 [citation:1][citation:4]
//        ;
//    RawDir *rawDir = OH_ResourceManager_OpenRawDir(this->_mNativeResMgr, path.c_str());
//    if (rawDir == nullptr)
//    {
//        LOGE("[Boo:HarmonyOS]::Failed to open asset directory: %s", assetPath.c_str());
//        return assetFiles;
//    }
//
//    // 2. 获取目录下的文件数量
//    int fileCount = OH_ResourceManager_GetRawFileCount(rawDir);
//    if (fileCount <= 0)
//    {
//        LOGW("[Boo:HarmonyOS]::Asset directory is empty: %s", assetPath.c_str());
//        OH_ResourceManager_CloseRawDir(rawDir);
//        return assetFiles;
//    }
//
//    // 3. 循环遍历，根据索引获取每个文件名
//    for (int i = 0; i < fileCount; ++i)
//    {
//        const char *fileName = OH_ResourceManager_GetRawFileName(rawDir, i);
//        if (fileName != nullptr)
//        {
//            // 可以在这里添加过滤逻辑，例如跳过 "." 和 ".." 等
//            assetFiles.emplace_back(fileName);
//        }
//    }
//    // 4. 关闭目录，释放资源
//    OH_ResourceManager_CloseRawDir(rawDir);
//#endif
//    return assetFiles;
//}
//
//void HarmonyOS::loadImage(const std::string &assetPath, std::vector<uint8_t> &pixels, int &width, int &height,
//                          int &channels)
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
//    unsigned char *_pixels =
//        stbi_load_from_memory(buffer.data(), static_cast<int>(buffer.size()), &width, &height, &channels,
//                              STBI_rgb_alpha // 强制转换为 RGBA
//        );
//    if (!_pixels)
//    {
//        LOGE("[Boo:HarmonyOS]::Failed to load texture with stb_image: %s (error: %s)", assetPath.c_str(),
//             stbi_failure_reason());
//        return;
//    }
//    std::string name = std::filesystem::path(assetPath).stem().string();
//    // 3. 创建纹理数据
//    channels = 4; // STBI_rgb_alpha 强制为 4 通道
//    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels),
//                                  static_cast<const uint8_t *>(_pixels) + (width * height * channels));
//    // 4. 释放 stb_image 内存
//    stbi_image_free(_pixels);
//}
//void HarmonyOS::loadText(const std::string &assetPath, std::string &text)
//{
//    text = "";
//#if defined(BOO_PLATFORM_HARMONYOS)
//    if (this->_mNativeResMgr == nullptr)
//    {
//        // 初始化失败处理
//        return;
//    }
//    std::string path = "assets/" + assetPath;
//    RawFile *rawFile = OH_ResourceManager_OpenRawFile(this->_mNativeResMgr, path.c_str());
//    if (rawFile == nullptr)
//    {
//        LOGE("[Boo:HarmonyOS]::Failed to open asset: %s", assetPath.c_str());
//        return;
//    }
//    // 2. 获取文件大小
//    long fileSize = OH_ResourceManager_GetRawFileSize(rawFile);
//    if (fileSize <= 0)
//    {
//        OH_ResourceManager_CloseRawFile(rawFile);
//        LOGE("[Boo:HarmonyOS]::Asset file size is zero: %s", assetPath.c_str());
//        return;
//    }
//    // 3. 读取数据到缓冲区
//    std::unique_ptr<char[]> buffer = std::make_unique<char[]>(fileSize + 1);
//    int32_t bytesRead = OH_ResourceManager_ReadRawFile(rawFile, buffer.get(), fileSize);
//    // 4. 关闭文件
//    OH_ResourceManager_CloseRawFile(rawFile);
//    if (bytesRead <= 0)
//    {
//        return;
//    }
//    buffer[bytesRead] = '\0';
//    text = std::string(buffer.get());
//#endif
//}
//void HarmonyOS::loadBinary(const std::string &assetPath, std::vector<uint8_t> &data)
//{
//    data.clear();
//#if defined(BOO_PLATFORM_HARMONYOS)
//    if (this->_mNativeResMgr == nullptr)
//    {
//        // 初始化失败处理
//        return;
//    }
//    std::string path = "assets/" + assetPath;
//    RawFile *rawFile = OH_ResourceManager_OpenRawFile(this->_mNativeResMgr, path.c_str());
//    if (rawFile == nullptr)
//    {
//        LOGE("[Boo:HarmonyOS]::Failed to open asset: %s", assetPath.c_str());
//        return;
//    }
//    // 2. 获取文件大小
//    long fileSize = OH_ResourceManager_GetRawFileSize(rawFile);
//    if (fileSize <= 0)
//    {
//        OH_ResourceManager_CloseRawFile(rawFile);
//        LOGE("[Boo:HarmonyOS]::Asset file size is zero: %s", assetPath.c_str());
//        return;
//    }
//    data.resize(fileSize);
//    int32_t bytesRead = OH_ResourceManager_ReadRawFile(rawFile, data.data(), fileSize);
//    // 4. 关闭文件
//    OH_ResourceManager_CloseRawFile(rawFile);
//#endif
//}
//void HarmonyOS::getLocalCache(std::string &path, std::string &cache)
//{
//    namespace fs = std::filesystem;
//    path.clear();
//    cache.clear();
//    if (this->_localFilesPath.empty())
//    {
//        LOGW("[Boo:HarmonyOS]::Local files path is empty");
//        return;
//    }
//    fs::path dir = fs::path(this->_localFilesPath) / "BooEngine" / Boo::game->getName();
//    std::error_code ec;
//    fs::create_directories(dir, ec);
//    if (ec)
//    {
//        LOGE("[Boo:HarmonyOS]::Create local cache directory failed: %s", ec.message().c_str());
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
//                    return;
//                }
//                LOGW("[Boo:HarmonyOS]::Read local cache failed (short read), recreating");
//                cache.clear();
//            }
//            else if (size == 0)
//            {
//                LOGW("[Boo:HarmonyOS]::Local cache is empty, recreating");
//            }
//            else
//            {
//                LOGW("[Boo:HarmonyOS]::tellg failed, recreating");
//            }
//            file.close();
//        }
//        else
//        {
//            LOGW("[Boo:HarmonyOS]::Open local cache failed, recreating");
//        }
//        std::error_code rmEc;
//        fs::remove(filePath, rmEc);
//    }
//    {
//        std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//        if (!out.is_open())
//        {
//            LOGE("[Boo:HarmonyOS]::Create local cache file failed: %s", filePath.string().c_str());
//            return;
//        }
//        out.write("{}", 2);
//        if (!out.good())
//        {
//            LOGE("[Boo:HarmonyOS]::Write empty json failed: %s", filePath.string().c_str());
//            return;
//        }
//        out.close();
//    }
//    path = filePath.string();
//    cache = "{}";
//}
//void HarmonyOS::updateLocalCache(std::string cache)
//{
//    if (cache.empty())
//    {
//        LOGW("[Boo:HarmonyOS]::updateLocalCache: cache is empty");
//        return;
//    }
//    LOGI("[Boo:HarmonyOS]::updateLocalCache: cache  = %s", cache.c_str());
//    namespace fs = std::filesystem;
//    fs::path dir = fs::path(this->_localFilesPath) / "BooEngine" / Boo::game->getName();
//    std::error_code ec;
//    fs::create_directories(dir, ec);
//    if (ec)
//    {
//        LOGE("[Boo:HarmonyOS]::Create local cache directory failed: %s", ec.message().c_str());
//        return;
//    }
//    fs::path filePath = dir / "local-cache.bin";
//    // 2. 打开文件：存在 -> 截断清空；不存在 -> 新建
//    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
//    if (!out.is_open())
//    {
//        LOGE("[Boo:HarmonyOS]::Open local cache file for write failed: %s",
//             filePath.string().c_str());
//        return;
//    }
//    // 3. 写入全部内容（二进制安全，content 可含 '\0'）
//    out.write(cache.data(), static_cast<std::streamsize>(cache.size()));
//    if (!out.good())
//    {
//        LOGE("[Boo:HarmonyOS]::Write local cache failed: %s",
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
//        LOGE("[Boo:HarmonyOS]::Flush/close local cache failed: %s",
//             filePath.string().c_str());
//        return;
//    }
//}