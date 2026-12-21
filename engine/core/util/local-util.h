#pragma once
#include <string>
#include "core/util/json-util.h"
namespace Boo {
    class LocalUtil{
        private:
            static json _localCache;
            static void _loadLocalCache(std::string &cacheContent);
            static void _saveLocalCache();
        public:
            static std::string localCachePath;
            static void init(const std::string& localCacheRoot);
            /**
             * @brief 保存整数到本地存储
             * 
             * @param key 键名
             * @param value 整数值
             */
            static void setInt(const std::string& key, int value);
            /**
             * @brief 从本地存储加载整数
             * 
             * @param key 键名
             * @param defaultValue 默认值
             * @return int 整数值
             */
            static int getInt(const std::string& key, int defaultValue = 0);
            /**
             * @brief 从本地存储移除整数
             * 
             * @param key 键名
             */
            static void removeInt(const std::string& key);
            /**
             * @brief 检查本地存储是否包含指定键名的整数
             * 
             * @param key 键名
             * @return true 包含
             * @return false 不包含
             */
            static bool hasInt(const std::string& key);
            /**
             * @brief 保存字符串到本地存储
             * 
             * @param key 键名
             * @param value 字符串值
             */
            static void setString(const std::string& key, const std::string& value);
            /**
             * @brief 从本地存储加载字符串
             * 
             * @param key 键名
             * @param defaultValue 默认值
             * @return std::string 字符串值
             */
            static std::string getString(const std::string& key, const std::string& defaultValue = "");
            /**
             * @brief 从本地存储移除字符串
             * 
             * @param key 键名
             */
            static void removeString(const std::string& key);
            /**
             * @brief 检查本地存储是否包含指定键名的字符串
             * 
             * @param key 键名
             * @return true 包含
             * @return false 不包含
             */
            static bool hasString(const std::string& key);
            /**
             * @brief 保存布尔值到本地存储
             * 
             * @param key 键名
             * @param value 布尔值
             */
            static void setBool(const std::string& key, bool value);
            /**
             * @brief 从本地存储加载布尔值
             * 
             * @param key 键名
             * @param defaultValue 默认值
             * @return bool 布尔值
             */
            static bool getBool(const std::string& key, bool defaultValue = false);
            /**
             * @brief 从本地存储移除布尔值
             * 
             * @param key 键名
             */
            static void removeBool(const std::string& key);
            /**
             * @brief 检查本地存储是否包含指定键名的布尔值
             * 
             * @param key 键名
             * @return true 包含
             * @return false 不包含
             */
            static bool hasBool(const std::string& key);
            /**
             * @brief 保存浮点数到本地存储
             * 
             * @param key 键名
             * @param value 浮点数值
             */
            static void setFloat(const std::string& key, float value);
            /**
             * @brief 从本地存储加载浮点数
             * 
             * @param key 键名
             * @param defaultValue 默认值
             * @return float 浮点数值
             */
            static float getFloat(const std::string& key, float defaultValue = 0.0f);
            /**
             * @brief 从本地存储移除浮点数
             * 
             * @param key 键名
             */
            static void removeFloat(const std::string& key);
            /**
             * @brief 检查本地存储是否包含指定键名的浮点数
             * 
             * @param key 键名
             * @return true 包含
             * @return false 不包含
             */
            static bool hasFloat(const std::string& key);
            
            /**
             * @brief 清除本地存储中的所有数据
             */
            static void clear();
    };
}
