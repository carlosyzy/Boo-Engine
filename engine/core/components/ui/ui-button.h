#pragma once
#include <functional>
#include <string>
#include "core/component/component.h"
#include "core/component/component-register.h"
#include "core/input/input-type.h"

namespace Boo
{
    class Node2D;
    class UISprite;

    /**
     * @brief 按钮类型
     */
    enum class EUIButtonType
    {
        /**
         * @brief 无反馈：点击无视觉效果，仅触发回调(默认)
         */
        None,
        /**
         * @brief 缩放反馈：按下时缩放到按压缩放值，抬起时恢复
         */
        Scale,
        /**
         * @brief 图片反馈：按下时切换按压图片，抬起时恢复（需UISprite组件）
         */
        Image,
    };

    class UIButton : public Component
    {
    public:
        UIButton(std::string name, Node *node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void OnDisable() override;
        void OnDestroy() override;
        ~UIButton() override;

        /**
         * @brief 设置按钮反馈类型
         */
        void setType(EUIButtonType type);

        /**
         * @brief 设置正常状态缩放（按下抬起后恢复到的缩放）
         */
        void setNormalScale(float x, float y, float z);

        /**
         * @brief 设置按下状态缩放（默认 1.2 倍）
         */
        void setPressedScale(float x, float y, float z);

        /**
         * @brief 设置正常状态图片（空串则不切换）
         */
        void setNormalTexture(std::string texture);

        /**
         * @brief 设置按下状态图片（空串则不切换）
         */
        void setPressedTexture(std::string texture);

        /**
         * @brief 设置点击回调（抬起时触发）
         */
        void setOnClickListener(std::function<void(FNodeTouchEvent &event)> callback);

    private:
        Node2D *_node2d;
        UISprite *_sprite;

        EUIButtonType _type;
        Vec3 _originScale;
        Vec3 _normalScale;
        Vec3 _pressedScale;
        std::string _normalTexture;
        std::string _pressedTexture;
        std::function<void(FNodeTouchEvent &event)> _onClickCallback;

        bool _isPressed;

        // 缩放过渡动画
        float _animDuration; // 动画时长(秒)
        float _animTime;     // 已进行时间
        bool _isAnimating;
        Vec3 _animFromScale;
        Vec3 _animToScale;

        uint64_t _touchStartID = 0;
        uint64_t _touchEndID = 0;

        void _registerTouchEvents();
        void _unregisterTouchEvents();
        void _applyPressed();
        void _applyNormal(FNodeTouchEvent *event = nullptr, bool instant = false);
        void _startScaleAnim(const Vec3 &target);
        void _updateScaleAnim(float deltaTime);
        void _triggerClick(FNodeTouchEvent &event);
    };

    REGISTER_COMPONENT(UIButton, "UIButton")
}
