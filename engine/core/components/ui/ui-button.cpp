#include "ui-button.h"
#include "core/scene/node-2d.h"
#include "core/renderer/ui/ui-sprite.h"
#include "boo.h"
#include "log.h"

namespace Boo
{
    UIButton::UIButton(std::string name, Node *node, std::string uuid)
        : Component(name, node, uuid)
        , _node2d(nullptr)
        , _sprite(nullptr)
        , _type(EUIButtonType::None)
        , _originScale(1.0f, 1.0f, 1.0f)
        , _normalScale(1.0f, 1.0f, 1.0f)
        , _pressedScale(1.2f, 1.2f, 1.2f)
        , _isPressed(false)
        , _animDuration(0.1f)
        , _animTime(0.0f)
        , _isAnimating(false)
        , _animFromScale(1.0f, 1.0f, 1.0f)
        , _animToScale(1.0f, 1.0f, 1.0f)
    {
        _layer = EComponentLayer::Layer2D;
    }

    void UIButton::OnAwake()
    {
        _node2d = dynamic_cast<Node2D *>(_node);

        if (_node2d)
        {
            // 记录节点本身的缩放，反馈时在其基础上相乘
            _originScale = _node2d->getScale();
            _sprite = dynamic_cast<UISprite *>(_node2d->getComponent("UISprite"));
        }
    }

    void UIButton::OnEnable()
    {
        _registerTouchEvents();
    }

    void UIButton::Update(float deltaTime)
    {
        _updateScaleAnim(deltaTime);
    }

    void UIButton::LateUpdate(float deltaTime)
    {
    }

    void UIButton::OnDisable()
    {
        _unregisterTouchEvents();

        // 退出时立即恢复正常状态(不触发点击回调)
        _isAnimating = false;
        _applyNormal(nullptr, true);
    }

    void UIButton::OnDestroy()
    {
        _unregisterTouchEvents();
    }

    UIButton::~UIButton()
    {
        this->_node2d = nullptr;
        this->_sprite = nullptr;
    }

    void UIButton::setType(EUIButtonType type)
    {
        _type = type;
    }

    void UIButton::setNormalScale(float x, float y, float z)
    {
        _normalScale = Vec3(x, y, z);
    }

    void UIButton::setPressedScale(float x, float y, float z)
    {
        _pressedScale = Vec3(x, y, z);
    }

    void UIButton::setNormalTexture(std::string texture)
    {
        _normalTexture = texture;
    }

    void UIButton::setPressedTexture(std::string texture)
    {
        _pressedTexture = texture;
    }

    void UIButton::setOnClickListener(std::function<void(FNodeTouchEvent &event)> callback)
    {
        _onClickCallback = callback;
    }

    void UIButton::_registerTouchEvents()
    {
        if (!_node2d)
        {
            return;
        }

        // 按下：应用按压状态
        _touchStartID = input->onNodeTouchStart(_node2d, [this](FNodeTouchEvent &event)
                                                { this->_applyPressed(); },this, true);

        // 抬起：恢复正常状态并立即触发点击回调(不等恢复动画播完)
        _touchEndID = input->onNodeTouchEnd(_node2d, [this](FNodeTouchEvent &event)
                                            {
                                                this->_applyNormal(&event);
                                            },this, true);
    }

    void UIButton::_unregisterTouchEvents()
    {
        if (_node2d)
        {
            if (_touchStartID != 0)
            {
                input->offNodeTouch(_node2d, _touchStartID);
                _touchStartID = 0;
            }

            if (_touchEndID != 0)
            {
                input->offNodeTouch(_node2d, _touchEndID);
                _touchEndID = 0;
            }
        }
    }

    void UIButton::_applyPressed()
    {
        if (!_node2d)
        {
            return;
        }

        if (_isPressed)
        {
            return;
        }
        _isPressed = true;

        if (_type == EUIButtonType::Scale)
        {
            // 在节点本身缩放的基础上乘按压缩放，0.2秒过渡
            _startScaleAnim(Vec3(
                _originScale.getX() * _pressedScale.getX(),
                _originScale.getY() * _pressedScale.getY(),
                _originScale.getZ() * _pressedScale.getZ()));
        }
        else if (_type == EUIButtonType::Image && _sprite && !_pressedTexture.empty())
        {
            _sprite->setTexture(_pressedTexture);
        }
    }

    void UIButton::_applyNormal(FNodeTouchEvent *event, bool instant)
    {
        if (!_node2d)
        {
            return;
        }

        if (!_isPressed && !_isAnimating)
        {
            // 未处于按压/动画状态(异常路径)：保持原行为，仍尝试触发回调
            if (event)
            {
                _triggerClick(*event);
            }
            return;
        }
        _isPressed = false;

        if (_type == EUIButtonType::Scale)
        {
            // 在节点本身缩放的基础上乘正常缩放
            Vec3 target(
                _originScale.getX() * _normalScale.getX(),
                _originScale.getY() * _normalScale.getY(),
                _originScale.getZ() * _normalScale.getZ());

            if (instant)
            {
                // 立即恢复(禁用等场景)
                _isAnimating = false;
                _node2d->setScale(target.getX(), target.getY(), target.getZ());
                if (event)
                {
                    _triggerClick(*event);
                }
            }
            else
            {
                // 恢复动画照常播放，但立即触发点击回调(不等动画播完)
                _startScaleAnim(target);
                if (event)
                {
                    _triggerClick(*event);
                }
            }
        }
        else if (_type == EUIButtonType::Image && _sprite && !_normalTexture.empty())
        {
            _sprite->setTexture(_normalTexture);
            // 图片切换即时完成，立即触发回调
            if (event)
            {
                _triggerClick(*event);
            }
        }
        else if (_type == EUIButtonType::None)
        {
            // 无反馈：无视觉变化，仅触发点击回调
            if (event)
            {
                _triggerClick(*event);
            }
        }
    }

    void UIButton::_startScaleAnim(const Vec3 &target)
    {
        if (!_node2d)
        {
            return;
        }

        _animFromScale = _node2d->getScale();
        _animToScale = target;
        _animTime = 0.0f;
        _isAnimating = true;
    }

    void UIButton::_updateScaleAnim(float deltaTime)
    {
        if (!_isAnimating || !_node2d)
        {
            return;
        }

        _animTime += deltaTime;
        float t = _animTime / _animDuration;
        if (t >= 1.0f)
        {
            t = 1.0f;
            _isAnimating = false;
        }

        // smoothstep 缓动，过渡更自然
        float s = t * t * (3.0f - 2.0f * t);

        _node2d->setScale(
            _animFromScale.getX() + (_animToScale.getX() - _animFromScale.getX()) * s,
            _animFromScale.getY() + (_animToScale.getY() - _animFromScale.getY()) * s,
            _animFromScale.getZ() + (_animToScale.getZ() - _animFromScale.getZ()) * s);
    }

    void UIButton::_triggerClick(FNodeTouchEvent &event)
    {
        if (_onClickCallback && event.isIn)
        {
            _onClickCallback(event);
        }
    }
}
