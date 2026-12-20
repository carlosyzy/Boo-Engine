#include "local-util.h"
#include "boo.h"
#include "log.h"
#include "core/game.h"
#include "core/private/platform.h"
#include "core/platforms/macos/macos.h"
#include "core/platforms/windows/windows.h"
#include "core/platforms/linux/linux.h"
#include "core/platforms/android/android.h"
#include "core/platforms/harmonyos/harmonyos.h"

namespace Boo
{
    json LocalUtil::_localCache = json::object();
    std::string LocalUtil::localCachePath = "";
    /**
     * @brief 初始化本地存储目录
     *
     * @param localCacheRoot 本地缓存根目录
     */
    void LocalUtil::init(const std::string &localCacheRoot)
    {

        namespace fs = std::filesystem;
        std::error_code ec;
        fs::path dir = localCacheRoot;
        fs::create_directories(dir, ec);
        if (ec)
        {
            LOGE("[Boo:LocalUtil]::Create local cache directory failed: %s", ec.message().c_str());
            return;
        }
        fs::path filePath = dir / "local-cache.bin";
        LocalUtil::localCachePath = filePath.string();
        std::string cacheContent;
        LocalUtil::_loadLocalCache(cacheContent);
        if (!cacheContent.empty() && json::accept(cacheContent))
        {
            LocalUtil::_localCache = json::parse(cacheContent);
        }
        else
        {
            LocalUtil::_localCache = json::object();
        }

        LOGI("[Boo:LocalUtil]::LocalCache filePath: %s", LocalUtil::localCachePath.c_str());
    }


    void LocalUtil::_loadLocalCache(std::string &cacheContent)
    {
        namespace fs = std::filesystem;
        std::error_code ec;
        // 1. 尝试读取已有文件
        bool needRecreate = true; // 默认需要重建（文件不存在 / 读取失败）
        if (fs::exists(LocalUtil::localCachePath, ec) && !ec)
        {
            std::ifstream file(LocalUtil::localCachePath, std::ios::binary | std::ios::ate);
            if (file.is_open())
            {
                std::streamoff size = file.tellg();
                if (size > 0)
                {
                    cacheContent.resize(static_cast<size_t>(size));
                    file.seekg(0, std::ios::beg);
                    file.read(cacheContent.data(), size);
                    if (file.gcount() == size && file.good())
                    {
                        file.close();
                        return; // 读取成功，直接返回
                    }
                    LOGW("[Boo:LocalUtil]::Read local cache failed (short read), recreating");
                    cacheContent.clear();
                }
                else if (size == 0)
                {
                    // 空文件视为异常内容，重建并写入 "{}"
                    LOGW("[Boo:LocalUtil]::Local cache is empty, recreating");
                }
                else
                {
                    LOGW("[Boo:LocalUtil]::tellg failed on local cache, recreating");
                }
                file.close();
            }
            else
            {
                LOGW("[Boo:LocalUtil]::Open local cache failed, recreating");
            }
        }
        // 3. 异常：删除旧文件（如果存在）
        if (needRecreate && fs::exists(LocalUtil::localCachePath, ec) && !ec)
        {
            std::error_code rmEc;
            fs::remove(LocalUtil::localCachePath, rmEc);
            if (rmEc)
            {
                LOGE("[Boo:LocalUtil]::Remove broken local cache failed: %s", rmEc.message().c_str());
                // 删不掉也没关系，下面 trunc 会覆盖
            }
        }
        // 4. 重建并写入 "{}"
        {
            std::ofstream out(LocalUtil::localCachePath, std::ios::binary | std::ios::trunc);
            if (!out.is_open())
            {
                LOGE("[Boo:LocalUtil]::Create local cache file failed: %s", LocalUtil::localCachePath.c_str());
                return;
            }
            const char kEmptyJson[] = "{}";
            out.write(kEmptyJson, sizeof(kEmptyJson) - 1); // 不写结尾 '\0'
            if (!out.good())
            {
                LOGE("[Boo:LocalUtil]::Write empty json to local cache failed: %s", LocalUtil::localCachePath.c_str());
                return;
            }
            out.close();
        }
        cacheContent = "{}"; // 本次调用也返回 "{}"，与磁盘内容一致
    }
    void LocalUtil::_saveLocalCache()
    {
        std::string cacheContent = LocalUtil::_localCache.dump();
        if (cacheContent.empty())
        {
            LOGW("[Boo:LocalUtil]::updateLocalCache: cache is empty");
            return;
        }
        namespace fs = std::filesystem;
        fs::path filePath = LocalUtil::localCachePath;
        // 2. 打开文件：存在 -> 截断清空；不存在 -> 新建
        std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
        if (!out.is_open())
        {
            LOGE("[Boo:LocalUtil]::Open local cache file for write failed: %s", filePath.string().c_str());
            return;
        }
        // 3. 写入全部内容（二进制安全，cache 可含 '\0'）
        out.write(cacheContent.data(), static_cast<std::streamsize>(cacheContent.size()));
        if (!out.good())
        {
            LOGE("[Boo:LocalUtil]::Write local cache failed: %s",
                 filePath.string().c_str());
            // 写失败：尽量不留半截文件，删掉
            out.close();
            std::error_code rmEc;
            fs::remove(filePath, rmEc);
            return;
        }
        out.close();
        if (!out.good())
        {
            LOGE("[Boo:LocalUtil]::Flush/close local cache failed: %s",
                 filePath.string().c_str());
            return;
        }
    }
    void LocalUtil::setInt(const std::string &key, int value)
    {
        // 实现将整数保存到本地存储的逻辑
        LocalUtil::_localCache[key] = value;
        LocalUtil::_saveLocalCache();
    }
    int LocalUtil::getInt(const std::string &key, int defaultValue)
    {
        // 实现从本地存储加载整数的逻辑
        if (LocalUtil::_localCache.contains(key))
        {
            return LocalUtil::_localCache[key].get<int>();
        }
        else
        {
            LocalUtil::setInt(key, defaultValue);
            return defaultValue;
        }
    }
    void LocalUtil::removeInt(const std::string &key)
    {
        // 实现从本地存储移除整数的逻辑
        LocalUtil::_localCache.erase(key);
        LocalUtil::_saveLocalCache();
    }
    bool LocalUtil::hasInt(const std::string &key)
    {
        // 实现检查本地存储是否包含指定键名的整数的逻辑
        return LocalUtil::_localCache.contains(key);
    }
    /**
     * @brief 保存字符串到本地存储
     *
     * @param key 键名
     * @param value 字符串值
     */
    void LocalUtil::setString(const std::string &key, const std::string &value)
    {
        // 实现将字符串保存到本地存储的逻辑
        LocalUtil::_localCache[key] = value;
        LocalUtil::_saveLocalCache();
    }
    std::string LocalUtil::getString(const std::string &key, const std::string &defaultValue)
    {
        // 实现从本地存储加载字符串的逻辑
        if (LocalUtil::_localCache.contains(key))
        {
            return LocalUtil::_localCache[key].get<std::string>();
        }
        else
        {
            LocalUtil::setString(key, defaultValue);
            return defaultValue;
        }
    }
    void LocalUtil::removeString(const std::string &key)
    {
        // 实现从本地存储移除字符串的逻辑
        LocalUtil::_localCache.erase(key);
        LocalUtil::_saveLocalCache();
    }
    bool LocalUtil::hasString(const std::string &key)
    {
        // 实现检查本地存储是否包含指定键名的字符串的逻辑
        return LocalUtil::_localCache.contains(key);
    }
    /**
     * @brief 保存布尔值到本地存储
     *
     * @param key 键名
     * @param value 布尔值
     */
    void LocalUtil::setBool(const std::string &key, bool value)
    {
        // 实现将布尔值保存到本地存储的逻辑
        LocalUtil::_localCache[key] = value;
        LocalUtil::_saveLocalCache();
    }
    /**
     * @brief 从本地存储加载布尔值
     *
     * @param key 键名
     * @param defaultValue 默认布尔值
     * @return bool 布尔值
     */
    bool LocalUtil::getBool(const std::string &key, bool defaultValue)
    {
        // 实现从本地存储加载布尔值的逻辑
        if (LocalUtil::_localCache.contains(key))
        {
            return LocalUtil::_localCache[key].get<bool>();
        }
        else
        {
            LocalUtil::setBool(key, defaultValue);
            return defaultValue;
        }
    }
    /**
     * @brief 从本地存储移除布尔值
     *
     * @param key 键名
     */
    void LocalUtil::removeBool(const std::string &key)
    {
        // 实现从本地存储移除布尔值的逻辑
        LocalUtil::_localCache.erase(key);
        LocalUtil::_saveLocalCache();
    }
    bool LocalUtil::hasBool(const std::string &key)
    {
        // 实现检查本地存储是否包含指定键名的布尔值的逻辑
        return LocalUtil::_localCache.contains(key);
    }
    void LocalUtil::setFloat(const std::string &key, float value)
    {
        // 实现将浮点数保存到本地存储的逻辑
        LocalUtil::_localCache[key] = value;
        LocalUtil::_saveLocalCache();
    }
    float LocalUtil::getFloat(const std::string &key, float defaultValue)
    {
        // 实现从本地存储加载浮点数的逻辑
        if (LocalUtil::_localCache.contains(key))
        {
            return LocalUtil::_localCache[key].get<float>();
        }
        else
        {
            LocalUtil::setFloat(key, defaultValue);
            return defaultValue;
        }
    }
    void LocalUtil::removeFloat(const std::string &key)
    {
        // 实现从本地存储移除浮点数的逻辑
        LocalUtil::_localCache.erase(key);
        LocalUtil::_saveLocalCache();
    }
    bool LocalUtil::hasFloat(const std::string &key)
    {
        // 实现检查本地存储是否包含指定键名的浮点数的逻辑
        return LocalUtil::_localCache.contains(key);
    }
    /**
     * @brief 清除本地存储中的所有数据
     */
    void LocalUtil::clear()
    {
        // 实现清除本地存储中的所有数据的逻辑
        LocalUtil::_localCache.clear();
        LocalUtil::_saveLocalCache();
    }
} // namespace Boo

//         std::string localCacheContent;
// // 实现获取本地存储的逻辑
// #if defined(BOO_PLATFORM_MACOS)
//         game->getMacOS()->getLocalCache(LocalUtil::localCachePath, localCacheContent);
//         if (!localCacheContent.empty() && json::accept(localCacheContent))
//         {
//             LocalUtil::_localCache = json::parse(localCacheContent);
//         }else{
//             LocalUtil::_localCache = json::object();
//             game->getMacOS()->updateLocalCache(LocalUtil::_localCache.dump());
//         }
// #elif defined(BOO_PLATFORM_WINDOWS)
//         game->getWindows()->getLocalCache(LocalUtil::localCachePath, localCacheContent);
//         if (!localCacheContent.empty() && json::accept(localCacheContent))
//         {
//             LocalUtil::_localCache = json::parse(localCacheContent);
//         }else{
//             LocalUtil::_localCache = json::object();
//             game->getWindows()->updateLocalCache(LocalUtil::_localCache.dump());
//         }
// #elif defined(BOO_PLATFORM_LINUX)
//         game->getLinux()->getLocalCache(LocalUtil::localCachePath);
// #elif defined(BOO_PLATFORM_ANDROID)
//         game->getAndroid()->getLocalCache(LocalUtil::localCachePath, localCacheContent);
//         if (!localCacheContent.empty() && json::accept(localCacheContent))
//         {
//             LocalUtil::_localCache = json::parse(localCacheContent);
//         }else{
//             LocalUtil::_localCache = json::object();
//             game->getAndroid()->updateLocalCache(LocalUtil::_localCache.dump());
//         }
// #elif defined(BOO_PLATFORM_HARMONYOS)
//         game->getHarmonyOS()->getLocalCache(LocalUtil::localCachePath,localCacheContent);
// #endif