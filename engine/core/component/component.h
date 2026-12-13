#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "core/component/component-type.h"
#include "core/util/json-util.h"
namespace Boo
{
    // class
    class Node;
    class Component
    {
    protected:
        std::string _uuid;
        std::string _name;
        Node *_node;
        EComponentLayer _layer;

    protected:
        bool _isValid = false;
        bool _isEnabled = true;

    public:
        /**
         * @brief 组件标志位
         * 用于判断组件当前生命周期状态
         */
        int _flag = 0;
        void _awakeBefore();
        void _enableBefore();
        void _disableBefore();
        void _destroyBefore();
        void _privateDestroy();

    public:
        const std::string getUuid();
        const std::string getName();
        Node *getNode();
        EComponentLayer getLayer();
        bool getValid();

    public:
        bool getEnabled();
        bool getEnabledInHierarchy();
        /**
         * @brief 设置组件是否激活
         * @param enabled 是否激活
         */
        void setEnabled(bool enabled);
        /**
         * @brief 组件销毁函数
         */
        void destroy();

    public:
        Component(std::string name, Node *node, std::string uuid = "");
        /**
         * @brief 组件唤醒函数
         * 当前节点组件被唤醒时调用的函数
         * 如果节点不可见,则组件也不会被唤醒
         */
        virtual void OnAwake() = 0;
        /**
         * @brief 组件启用函数
         * 当前节点组件以及子节点组件的enable启用函数开始
         */
        virtual void OnEnable() = 0;
        /**
         * @brief 组件更新函数
         * @param deltaTime 时间步长
         * 当前节点组件以及子节点组件的update更新函数开始
         */
        virtual void Update(float deltaTime) = 0;
        /**
         * @brief 组件晚更新函数
         * @param deltaTime 时间步长
         * 当前节点组件以及子节点组件的update执行结束,lateUpdate更新函数开始
         */
        virtual void LateUpdate(float deltaTime) = 0;
        /**
         * @brief 组件禁用函数
         * 当前节点组件以及子节点组件的disable禁用函数开始
         */
        virtual void OnDisable() = 0;
        /**
         * @brief 组件销毁函数
         * 当前节点组件以及子节点组件的onDestroy销毁函数开始
         */
        virtual void OnDestroy() = 0;

        virtual ~Component();
    };

} // namespace Boo
