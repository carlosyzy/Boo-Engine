#pragma once
#include <functional>
#include <string>
#include "core/component/component.h"
#include "core/component/component-register.h"
#include "core/input/input-type.h"

namespace Boo
{
    class Node2D;

    /**
     * @brief 滑动条方向
     */
    enum class EUISliderDirection
    {
        /**
         * @brief 横向：滑块只刷新x坐标，y坐标固定为0，进度从左到右 0-1
         */
        Horizontal,
        /**
         * @brief 纵向：滑块只刷新y坐标，x坐标固定为0，进度从上到下 0-1
         */
        Vertical,
    };

    /**
     * @brief 滑动条组件
     * 绑定在父节点（背景/轨道）上，滑块bar作为其子节点，
     * 监听父节点触摸事件，根据触摸位置设置滑块坐标，
     * 滑块边缘不会超出父节点边界，并计算 0-1 的进度回调
     */
    class UISlider : public Component
    {
    public:
        UISlider(std::string name, Node *node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void OnDisable() override;
        void OnDestroy() override;
        ~UISlider() override;

        /**
         * @brief 设置滑动条方向（默认纵向）
         */
        void setDirection(EUISliderDirection direction);

        /**
         * @brief 设置滑块子节点名称（通过getChildByName查找，默认"bar"）
         */
        void setBarNode(std::string childName);

        /**
         * @brief 设置进度变化回调（触摸拖动时触发，参数为0-1进度）
         */
        void setOnProgressChanged(std::function<void(float progress)> callback);

        /**
         * @brief 获取当前进度(0-1)
         */
        float getProgress();

        /**
         * @brief 设置进度(0-1，超出范围会钳制)，并更新滑块位置(不触发回调)
         */
        void setProgress(float progress);

    private:
        Node2D *_node2d;
        Node2D *_barNode;
        std::string _barChildName;

        EUISliderDirection _direction;
        float _progress;
        bool _isDragging;

        std::function<void(float progress)> _onProgressChanged;

        uint64_t _touchStartID = 0;
        uint64_t _touchMoveID = 0;
        uint64_t _touchEndID = 0;

        void _registerTouchEvents();
        void _unregisterTouchEvents();
        void _onTouchStart(FNodeTouchEvent &event);
        void _onTouchMove(FNodeTouchEvent &event);
        void _onTouchEnd(FNodeTouchEvent &event);

        /**
         * @brief 根据触摸坐标(父节点本地坐标系)更新滑块位置并计算进度
         */
        void _updateBar(float localX, float localY);

        /**
         * @brief 计算滑块中心可移动范围(本地坐标系)，失败返回false
         */
        bool _getRange(float &minCenter, float &maxCenter);
    };

    REGISTER_COMPONENT(UISlider, "UISlider")
}
