#include "file-loader.h"
#include "log.h"
#include "libs/include/stb/stb_image.h"
namespace Boo {
FileLoader::FileLoader() {}
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
void FileLoader::setWindowAssetsPath(std::string windowAssetsPath) { this->_windowAssetsPath = windowAssetsPath; }
#elif defined(BOO_PLATFORM_ANDROID)
void FileLoader::setAndroidAssetsManager(std::string androidAssetsPath, AAssetManager *androidAssetsManager) {
    this->_androidAssetsPath = androidAssetsPath;
    this->_androidAssetsManager = androidAssetsManager;
}
#elif defined(BOO_PLATFORM_HARMONYOS)
void FileLoader::setNativeResourceManager(std::string androidAssetsPath, NativeResourceManager *mNativeResMgr) {
    this->_harmonyosAssetsPath = androidAssetsPath;
    this->_nativeResMgr = mNativeResMgr;
}
#endif
/**
 * @brief 加载图片
 * @param path 图片路径
 * @param pixels 图片像素数据
 * @param width 图片宽度
 * @param height 图片高度
 * @param channels 图片通道数
 */
void FileLoader::loadImage(const std::string &path, std::vector<uint8_t> &pixels, int &width, int &height,
                           int &channels) {
    width = 0;
    height = 0;
    channels = 0;
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
    std::filesystem::path _path = std::filesystem::path(this->_windowAssetsPath) / std::filesystem::path(path);
    if (!std::filesystem::exists(_path)) {
        LOGE("[Boo:FileLoader]::Asset file not found (path: %s)", path.c_str());
        return;
    }
    const void *_pixels = stbi_load(_path.string().c_str(), &width, &height, &channels, STBI_rgb_alpha);
    if (_pixels == nullptr) {
        LOGE("[Boo:FileLoader]::Failed to load texture asset (path: %s)", path.c_str());
        return;
    }
    channels = STBI_rgb_alpha;
    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels),
                                  static_cast<const uint8_t *>(_pixels) + (width * height * channels));
    stbi_image_free((void *)_pixels);
#elif defined(BOO_PLATFORM_ANDROID)
    std::vector<uint8_t> buffer;
    std::string _path = this->_androidAssetsPath + "/" + path;
    AAsset *asset = AAssetManager_open(this->_androidAssetsManager, _path.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("[Boo:FileLoader]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 获取文件大小
    off_t fileSize = AAsset_getLength(asset);
    if (fileSize <= 0) {
        LOGE("[Boo:FileLoader]::Asset file size is zero: %s", path.c_str());
        AAsset_close(asset);
        return;
    }
    // 读取文件内容
    buffer.resize(fileSize);
    int bytesRead = AAsset_read(asset, buffer.data(), fileSize);
    AAsset_close(asset);
    if (bytesRead != fileSize) {
        LOGE("[Boo:FileLoader]::Failed to read entire asset: %s (read %d of %lld bytes)", path.c_str(), bytesRead,
             (long long)fileSize);
        return;
    }
    // 从内存加载图片
    unsigned char *_pixels =
        stbi_load_from_memory(buffer.data(), static_cast<int>(buffer.size()), &width, &height, &channels,
                              STBI_rgb_alpha // 强制转换为 RGBA
        );
    if (!_pixels) {
        LOGE("[Boo:FileLoader]::Failed to load texture with stb_image: %s (error: %s)", path.c_str(),
             stbi_failure_reason());
        return;
    }
    // 3. 创建纹理数据
    channels = 4; // STBI_rgb_alpha 强制为 4 通道
    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels),
                                  static_cast<const uint8_t *>(_pixels) + (width * height * channels));
    // 4. 释放 stb_image 内存
    stbi_image_free(_pixels);
    if (bytesRead != fileSize) {
        LOGE("[Boo:FileLoader]::Failed to read entire asset: %s (read %d of %lld bytes)", path.c_str(), bytesRead,
             (long long)fileSize);
    }
#elif defined(BOO_PLATFORM_HARMONYOS)
    if (this->_nativeResMgr == nullptr) {
        // 初始化失败处理
        return;
    }
    std::vector<uint8_t> buffer;
    std::string _path = this->_harmonyosAssetsPath + "/" + path;
    RawFile *rawFile = OH_ResourceManager_OpenRawFile(this->_nativeResMgr, _path.c_str());
    if (rawFile == nullptr) {
        LOGE("[Boo:HarmonyOS]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 2. 获取文件大小
    long fileSize = OH_ResourceManager_GetRawFileSize(rawFile);
    if (fileSize <= 0) {
        OH_ResourceManager_CloseRawFile(rawFile);
        LOGE("[Boo:HarmonyOS]::Asset file size is zero: %s", path.c_str());
        return;
    }
    buffer.resize(fileSize);
    int32_t bytesRead = OH_ResourceManager_ReadRawFile(rawFile, buffer.data(), fileSize);
    // 4. 关闭文件
    OH_ResourceManager_CloseRawFile(rawFile);
    if (buffer.empty())
    {
        return;
    }
    // 从内存加载图片
    unsigned char *_pixels =stbi_load_from_memory(buffer.data(), static_cast<int>(buffer.size()), &width, &height, &channels,
                              STBI_rgb_alpha // 强制转换为 RGBA
        );
    if (!_pixels)
    {
        LOGE("[Boo:HarmonyOS]::Failed to load texture with stb_image: %s (error: %s)", path.c_str(),
             stbi_failure_reason());
        return;
    }
    // 3. 创建纹理数据
    channels = 4; // STBI_rgb_alpha 强制为 4 通道
    pixels = std::vector<uint8_t>(static_cast<const uint8_t *>(_pixels),
                                  static_cast<const uint8_t *>(_pixels) + (width * height * channels));
    // 4. 释放 stb_image 内存
    stbi_image_free(_pixels);
#endif
}
/**
 * @brief 加载文本文件
 * @param path 文本文件路径
 * @param text 文本文件内容
 */
void FileLoader::loadText(const std::string &path, std::string &text) {
    text = "";
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
    std::filesystem::path _path = std::filesystem::path(this->_windowAssetsPath) / std::filesystem::path(path);
    //  std::cout << "FileLoader::loadText:"<<_path.string() << std::endl;
    if (!std::filesystem::exists(_path)) {
        LOGE("[Boo:FileLoader]::Asset file not found (path: %s)", path.c_str());
        return;
    }
    std::ifstream file(_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        LOGE("[Boo:FileLoader]::Failed to open file (path: %s)", path.c_str());
        return;
    }
    size_t fileSize = static_cast<size_t>(file.tellg());
    text.resize(fileSize);
    file.seekg(0);
    file.read((char *)text.data(), fileSize);
    file.close();
#elif defined(BOO_PLATFORM_ANDROID)
    std::string _path = this->_androidAssetsPath + "/" + path;
    // 打开 asset 文件
    AAsset *asset = AAssetManager_open(this->_androidAssetsManager, _path.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("[Boo:FileLoader]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 获取文件大小
    off_t fileSize = AAsset_getLength(asset);
    if (fileSize <= 0) {
        LOGE("[Boo:FileLoader]::Asset file size is zero: %s", path.c_str());
        AAsset_close(asset);
        return;
    }
    // 读取文件内容到字符串
    text.resize(fileSize);
    int bytesRead = AAsset_read(asset, &text[0], fileSize);
    AAsset_close(asset);
    if (bytesRead != fileSize) {
        LOGE("[Boo:FileLoader]::Failed to read entire asset: %s (read %d of %lld bytes)", path.c_str(), bytesRead,
             (long long)fileSize);
    }
#elif defined(BOO_PLATFORM_HARMONYOS)
    if (this->_nativeResMgr == nullptr) {
        // 初始化失败处理
        return;
    }
    std::string _path = this->_harmonyosAssetsPath + "/" + path;
    RawFile *rawFile = OH_ResourceManager_OpenRawFile(this->_nativeResMgr, _path.c_str());
    if (rawFile == nullptr) {
        LOGE("[Boo:HarmonyOS]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 2. 获取文件大小
    long fileSize = OH_ResourceManager_GetRawFileSize(rawFile);
    if (fileSize <= 0) {
        OH_ResourceManager_CloseRawFile(rawFile);
        LOGE("[Boo:HarmonyOS]::Asset file size is zero: %s", path.c_str());
        return;
    }
    // 3. 读取数据到缓冲区
    std::unique_ptr<char[]> buffer = std::make_unique<char[]>(fileSize + 1);
    int32_t bytesRead = OH_ResourceManager_ReadRawFile(rawFile, buffer.get(), fileSize);
    // 4. 关闭文件
    OH_ResourceManager_CloseRawFile(rawFile);
    if (bytesRead <= 0) {
        return;
    }
    buffer[bytesRead] = '\0';
    text = std::string(buffer.get());
#endif
}
/**
 * @brief 加载二进制文件
 * @param path 二进制文件路径
 * @param bytes 二进制文件内容
 */
void FileLoader::loadBinary(const std::string &path, std::vector<uint8_t> &bytes) {
    bytes.clear();
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
    std::filesystem::path _path = std::filesystem::path(this->_windowAssetsPath) / std::filesystem::path(path);
    if (!std::filesystem::exists(_path)) {
        LOGE("[Boo:FileLoader]::Asset file not found (path: %s)", path.c_str());
        return;
    }
    std::ifstream file(_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        LOGE("[Boo:FileLoader]::Failed to open file (path: %s)", path.c_str());
        return;
    }
    size_t fileSize = static_cast<size_t>(file.tellg());
    bytes.resize(fileSize);
    file.seekg(0);
    file.read((char *)bytes.data(), fileSize);
    file.close();
#elif defined(BOO_PLATFORM_ANDROID)
    // 打开 asset 文件
    std::string _path = this->_androidAssetsPath + "/" + path;
    AAsset *asset = AAssetManager_open(this->_androidAssetsManager, _path.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("[Boo:FileLoader]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 获取文件大小
    off_t fileSize = AAsset_getLength(asset);
    if (fileSize <= 0) {
        LOGE("[Boo:FileLoader]::Asset file size is zero: %s", path.c_str());
        AAsset_close(asset);
        return;
    }
    // 读取文件内容
    bytes.resize(fileSize);
    int bytesRead = AAsset_read(asset, bytes.data(), fileSize);
    AAsset_close(asset);
    if (bytesRead != fileSize) {
        LOGE("[Boo:FileLoader]::Failed to read entire asset: %s (read %d of %lld bytes)", path.c_str(), bytesRead,
             (long long)fileSize);
    }
#elif defined(BOO_PLATFORM_HARMONYOS)
    if (this->_nativeResMgr == nullptr) {
        // 初始化失败处理
        return;
    }
    std::string _path = this->_harmonyosAssetsPath + "/" + path;
    RawFile *rawFile = OH_ResourceManager_OpenRawFile(this->_nativeResMgr, _path.c_str());
    if (rawFile == nullptr) {
        LOGE("[Boo:HarmonyOS]::Failed to open asset: %s", path.c_str());
        return;
    }
    // 2. 获取文件大小
    long fileSize = OH_ResourceManager_GetRawFileSize(rawFile);
    if (fileSize <= 0) {
        OH_ResourceManager_CloseRawFile(rawFile);
        LOGE("[Boo:HarmonyOS]::Asset file size is zero: %s", path.c_str());
        return;
    }
    bytes.resize(fileSize);
    int32_t bytesRead = OH_ResourceManager_ReadRawFile(rawFile, bytes.data(), fileSize);
    // 4. 关闭文件
    OH_ResourceManager_CloseRawFile(rawFile);
#endif
}

FileLoader::~FileLoader() {}
}