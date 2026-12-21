#include "ui-slider.h"
#include "core/scene/node-2d.h"
#include "boo.h"
#include "log.h"

namespace Boo
{
    UISlider::UISlider(std::string name, Node *node, std::string uuid)
        : Component(name, node, uuid)
        , _node2d(nullptr)
        , _barNode(nullptr)
        , _barChildName("bar")
        , _direction(EUISliderDirection::Vertical)
        , _progress(0.0f)
        , _isDragging(false)
    {
        _layer = EComponentLayer::Layer2D;
    }

    void UISlider::OnAwake()
    {
        _node2d = dynamic_cast<Node2D *>(_node);

        // 查找滑块子节点
        if (_node && !_barChildName.empty())
        {
            _barNode = dynamic_cast<Node2D *>(_node->getChildByName(_barChildName));
        }

        // 根据滑块初始位置计算初始进度
        if (_node2d && _barNode)
        {
            const Vec3 &barPos = _barNode->getPosition();
            if (_direction == EUISliderDirection::Horizontal)
            {
                _updateBar(barPos.getX(), 0.0f);
            }
            else
            {
                _updateBar(0.0f, barPos.getY());
            }
        }
    }

    void UISlider::OnEnable()
    {
        _registerTouchEvents();
    }

    void UISlider::Update(float deltaTime)
    {
    }

    void UISlider::LateUpdate(float deltaTime)
    {
    }

    void UISlider::OnDisable()
    {
        _unregisterTouchEvents();
        _isDragging = false;
    }

    void UISlider::OnDestroy()
    {
        _unregisterTouchEvents();

        // 销毁时清除回调
        _onProgressChanged = nullptr;
    }

    UISlider::~UISlider()
    {
        this->_node2d = nullptr;
        this->_barNode = nullptr;
    }

    void UISlider::setDirection(EUISliderDirection direction)
    {
        _direction = direction;
    }

    void UISlider::setBarNode(std::string childName)
    {
        _barChildName = childName;

        if (_node && !childName.empty())
        {
            _barNode = dynamic_cast<Node2D *>(_node->getChildByName(childName));
        }
    }

    void UISlider::setOnProgressChanged(std::function<void(float progress)> callback)
    {
        _onProgressChanged = callback;
    }

    float UISlider::getProgress()
    {
        return _progress;
    }

    void UISlider::setProgress(float progress)
    {
        if (progress < 0.0f)
        {
            progress = 0.0f;
        }
        if (progress > 1.0f)
        {
            progress = 1.0f;
        }
        _progress = progress;

        if (!_node2d || !_barNode)
        {
            return;
        }

        float minCenter = 0.0f;
        float maxCenter = 0.0f;
        if (!_getRange(minCenter, maxCenter))
        {
            return;
        }

        const Vec3 &barPos = _barNode->getPosition();
        if (_direction == EUISliderDirection::Horizontal)
        {
            // 横向：左=0，右=1
            float x = minCenter + progress * (maxCenter - minCenter);
            _barNode->setPosition(x, 0.0f, barPos.getZ());
        }
        else
        {
            // 纵向：上=0，下=1
            float y = maxCenter - progress * (maxCenter - minCenter);
            _barNode->setPosition(0.0f, y, barPos.getZ());
        }
    }

    void UISlider::_registerTouchEvents()
    {
        if (!_node2d)
        {
            return;
        }
        // 触摸开始：按住滑块并更新位置
        _touchStartID = input->onNodeTouchStart(_node2d, [this](FNodeTouchEvent &event)
                                                { this->_onTouchStart(event); }, this, true);

        // 触摸移动：跟随触摸位置更新滑块
        _touchMoveID = input->onNodeTouchMove(_node2d, [this](FNodeTouchEvent &event)
                                              { this->_onTouchMove(event); }, this, true);

        // 触摸结束：释放滑块
        _touchEndID = input->onNodeTouchEnd(_node2d, [this](FNodeTouchEvent &event)
                                            { this->_onTouchEnd(event); }, this, true);
    }

    void UISlider::_unregisterTouchEvents()
    {
        if (_node2d)
        {
            if (_touchStartID != 0)
            {
                input->offNodeTouch(_node2d, _touchStartID);
                _touchStartID = 0;
            }

            if (_touchMoveID != 0)
            {
                input->offNodeTouch(_node2d, _touchMoveID);
                _touchMoveID = 0;
            }

            if (_touchEndID != 0)
            {
                input->offNodeTouch(_node2d, _touchEndID);
                _touchEndID = 0;
            }
        }
    }

    void UISlider::_onTouchStart(FNodeTouchEvent &event)
    {
        _isDragging = true;

        // event.x/event.y 为父节点本地坐标系（父节点不移动，无抖动问题）
        _updateBar(event.x, event.y);
    }

    void UISlider::_onTouchMove(FNodeTouchEvent &event)
    {
        if (!_isDragging)
        {
            return;
        }

        _updateBar(event.x, event.y);
    }

    void UISlider::_onTouchEnd(FNodeTouchEvent &event)
    {
        _isDragging = false;
    }

    bool UISlider::_getRange(float &minCenter, float &maxCenter)
    {
        if (!_node2d || !_barNode)
        {
            return false;
        }

        // 父节点(轨道)边界：本地坐标系中，锚点为原点
        const Size &trackSize = _node2d->getSize();
        const Vec2 &trackAnchor = _node2d->getAnchor();
        const Size &barSize = _barNode->getSize();
        const Vec2 &barAnchor = _barNode->getAnchor();

        if (_direction == EUISliderDirection::Horizontal)
        {
            float trackLeft = -trackSize.getWidth() * trackAnchor.getX();
            float trackRight = trackLeft + trackSize.getWidth();

            // 滑块左侧不超过轨道左边界，右侧不超过右边界
            minCenter = trackLeft + barSize.getWidth() * barAnchor.getX();
            maxCenter = trackRight - barSize.getWidth() * (1.0f - barAnchor.getX());
        }
        else
        {
            float trackBottom = -trackSize.getHeight() * trackAnchor.getY();
            float trackTop = trackBottom + trackSize.getHeight();

            // 滑块下侧不超过轨道下边界，上侧不超过上边界
            minCenter = trackBottom + barSize.getHeight() * barAnchor.getY();
            maxCenter = trackTop - barSize.getHeight() * (1.0f - barAnchor.getY());
        }
        return true;
    }

    void UISlider::_updateBar(float localX, float localY)
    {
        if (!_node2d || !_barNode)
        {
            return;
        }

        float minCenter = 0.0f;
        float maxCenter = 0.0f;
        if (!_getRange(minCenter, maxCenter))
        {
            return;
        }

        const Vec3 &barPos = _barNode->getPosition();

        if (_direction == EUISliderDirection::Horizontal)
        {
            // 横向：只刷新x坐标，y固定为0
            float x = localX;
            if (x < minCenter)
            {
                x = minCenter;
            }
            if (x > maxCenter)
            {
                x = maxCenter;
            }

            _barNode->setPosition(x, 0.0f, barPos.getZ());

            // 进度：从左(0)到右(1)
            if (maxCenter > minCenter)
            {
                _progress = (x - minCenter) / (maxCenter - minCenter);
            }
            else
            {
                _progress = 0.0f;
            }
        }
        else
        {
            // 纵向：只刷新y坐标，x固定为0
            float y = localY;
            if (y < minCenter)
            {
                y = minCenter;
            }
            if (y > maxCenter)
            {
                y = maxCenter;
            }

            _barNode->setPosition(0.0f, y, barPos.getZ());

            // 进度：从上(0)到下(1)
            if (maxCenter > minCenter)
            {
                _progress = (maxCenter - y) / (maxCenter - minCenter);
            }
            else
            {
                _progress = 0.0f;
            }
        }

        // 触发进度回调
        if (_onProgressChanged)
        {
            _onProgressChanged(_progress);
        }
    }
}
