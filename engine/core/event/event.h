#pragma once
#include <string>
#include <functional>
#include <mutex>
#include <map>
#include <variant> // variant 头文件
#include <unordered_map>
#include <vector>
#include <typeindex> // 添加type_index支持
#include "core/component/component.h"

namespace Boo
{
    /**
     * @brief 启动事件
     */
    const std::string EventEngine_Launch = "Launch";
    /**
     * @brief 窗口恢复事件
     */
    const std::string EventEngine_Window_Restore = "Window_restore";
    /**
     * @brief 窗口最小化事件
     */
    const std::string EventEngine_Window_Minimize = "Window_minimize";

    class Event
    {
    private:
        // 使用唯一ID标识监听器
        uint64_t next_id_ = 0;
        struct Listener
        {
            std::string targetUuid;
            std::function<void()> callback;
            uint64_t id; // 唯一标识符
            Listener(std::function<void()> cb, uint64_t id,std::string targetUuid)
                : callback(std::move(cb)), id(id),targetUuid(targetUuid) {} // 使用 std::move 移动构造函数
        };
        std::unordered_map<std::string, std::vector<Listener>> _listeners;

        // 带整数参数的监听器
        struct ListenerWithInt
        {
            std::string targetUuid;
            std::function<void(int)> callback;
            uint64_t id;
            ListenerWithInt(std::function<void(int)> cb, uint64_t id,std::string targetUuid)
                : callback(std::move(cb)), id(id),targetUuid(targetUuid) {}
        };
        std::unordered_map<std::string, std::vector<ListenerWithInt>> _listenersWithInt;
        // 带字符串参数的监听器
        struct ListenerWithStr
        {
            std::function<void(std::string)> callback;
            std::string targetUuid;
            uint64_t id;
            ListenerWithStr(std::function<void(std::string)> cb, uint64_t id,std::string targetUuid)
                : callback(std::move(cb)), id(id),targetUuid(targetUuid) {}
        };
        std::unordered_map<std::string, std::vector<ListenerWithStr>> _listenersWithStr;

    public:
        Event();  // 使用default实现
        ~Event(); // 使用default实现
        uint64_t on(const std::string &eventName, std::function<void()> call, Component *target = nullptr)
        {
            std::string targetUuid = target != nullptr ? target->getUuid() : "";
            uint64_t id = this->next_id_++;
            this->_listeners[eventName].emplace_back(std::move(call), id,targetUuid);
            return id;
        }

        // 带整数参数的事件监听
        uint64_t on(const std::string &eventName, std::function<void(int)> call, Component *target = nullptr)
        {
            std::string targetUuid = target != nullptr ? target->getUuid() : "";
            uint64_t id = this->next_id_++;
            this->_listenersWithInt[eventName].emplace_back(std::move(call), id,targetUuid);
            return id;
        }
        // 带字符串参数的事件监听
        uint64_t on(const std::string &eventName, std::function<void(std::string)> call, Component *target = nullptr)
        {
            std::string targetUuid = target != nullptr ? target->getUuid() : "";
            uint64_t id = this->next_id_++;
            this->_listenersWithStr[eventName].emplace_back(std::move(call), id,targetUuid);
            return id;
        }

        /**
         * @brief 移除指定ID的事件监听器
         * @param eventName 事件名称
         * @param id 监听器ID
         */
        void off(uint64_t id)
        {
            for (auto it = this->_listeners.begin(); it != this->_listeners.end(); ++it)
            {
                auto &listeners = it->second;
                for (auto listenerIt = listeners.begin(); listenerIt != listeners.end(); ++listenerIt)
                {
                    if (listenerIt->id == id)
                    {
                        listeners.erase(listenerIt);
                        return;
                    }
                }
            }
            // 同时移除带参数的监听器
            for (auto it = this->_listenersWithInt.begin(); it != this->_listenersWithInt.end(); ++it)
            {
                auto &listeners = it->second;
                for (auto listenerIt = listeners.begin(); listenerIt != listeners.end(); ++listenerIt)
                {
                    if (listenerIt->id == id)
                    {
                        listeners.erase(listenerIt);
                        return;
                    }
                }
            }
            // 同时移除带字符串参数的监听器
            for (auto it = this->_listenersWithStr.begin(); it != this->_listenersWithStr.end(); ++it)
            {
                auto &listeners = it->second;
                for (auto listenerIt = listeners.begin(); listenerIt != listeners.end(); ++listenerIt)
                {
                    if (listenerIt->id == id)
                    {
                        listeners.erase(listenerIt);
                        return;
                    }
                }
            }
        }
        /**
         * @brief 移除指定事件的所有监听器
         * @param eventName 事件名称
         */
        void off(const std::string &eventName)
        {
            auto it = _listeners.find(eventName);
            if (it != _listeners.end())
            {
                size_t count = it->second.size();
                _listeners.erase(it);
            }
            auto it2 = _listenersWithInt.find(eventName);
            if (it2 != _listenersWithInt.end())
            {
                _listenersWithInt.erase(it2);
            }
            auto it3 = _listenersWithStr.find(eventName);
            if (it3 != _listenersWithStr.end())
            {
                _listenersWithStr.erase(it3);
            }
        }
        /**
         * @brief 触发事件
         * @param eventName 事件名称
         */
        void emit(const std::string &eventName)
        {
            auto it = this->_listeners.find(eventName);
            if (it != this->_listeners.end())
            {
                for (auto &listener : it->second)
                {
                    listener.callback();
                }
            }
        }

        /**
         * @brief 触发带整数参数的事件
         * @param eventName 事件名称
         * @param value 整数值
         */
        void emit(const std::string &eventName, int value)
        {
            auto it = this->_listenersWithInt.find(eventName);
            if (it != this->_listenersWithInt.end())
            {
                for (auto &listener : it->second)
                {
                    listener.callback(value);
                }
            }
        }
        /**
         * @brief 触发带字符串参数的事件
         * @param eventName 事件名称
         * @param value 字符串值
         */
        void emit(const std::string &eventName, std::string value)
        {
            auto it = this->_listenersWithStr.find(eventName);
            if (it != this->_listenersWithStr.end())
            {
                for (auto &listener : it->second)
                {
                    listener.callback(value);
                }
            }
        }
    };

} // namespace Boo