#pragma once
#include "core/builtin/platform.h"
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
#include <filesystem>
#include <fstream>
#elif defined(BOO_PLATFORM_ANDROID)
#include <dlfcn.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#elif defined(BOO_PLATFORM_HARMONYOS)
#include <dlfcn.h>
#include <js_native_api.h>
#include <js_native_api_types.h>
#include "rawfile/raw_file_manager.h"
#endif
// 文件加载器
namespace Boo
{
    class FileLoader
    {
    private:
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
        std::string _windowAssetsPath;
#elif defined(BOO_PLATFORM_ANDROID)
        std::string _androidAssetsPath;
        AAssetManager *_androidAssetsManager = nullptr;
#elif defined(BOO_PLATFORM_HARMONYOS)
        NativeResourceManager *_nativeResMgr = nullptr;
        std::string _harmonyosAssetsPath;
#endif
    public:
        FileLoader();
#if defined(BOO_PLATFORM_MACOS) || defined(BOO_PLATFORM_WINDOWS) || defined(BOO_PLATFORM_LINUX)
       void setWindowAssetsPath(std::string windowAssetsPath);
#elif defined(BOO_PLATFORM_ANDROID)
        void setAndroidAssetsManager(std::string androidAssetsPath,AAssetManager *androidAssetsManager);
#elif defined(BOO_PLATFORM_HARMONYOS)
        void setNativeResourceManager(std::string androidAssetsPath,NativeResourceManager *mNativeResMgr);
#endif
        /**
         * @brief 加载图片
         * @param path 图片路径
         * @param pixels 图片像素数据
         * @param width 图片宽度
         * @param height 图片高度
         * @param channels 图片通道数
         */
        void loadImage(const std::string &path, std::vector<uint8_t> &pixels, int &width, int &height, int &channels);
        /**
         * @brief 加载文本文件
         * @param path 文本文件路径
         * @param text 文本文件内容
         */
        void loadText(const std::string &path, std::string &text);
        /**
         * @brief 加载二进制文件
         * @param path 二进制文件路径
         * @param bytes 二进制文件内容
         */
        void loadBinary(const std::string &path, std::vector<uint8_t> &bytes);
        ~FileLoader();
    };
}