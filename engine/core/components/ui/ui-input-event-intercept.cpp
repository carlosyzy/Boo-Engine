#include "ui-input-event-intercept.h"
#include "core/scene/node-2d.h"
#include "boo.h"
#include "log.h"

namespace Boo
{
    UIInputEventIntercept::UIInputEventIntercept(std::string name, Node *node, std::string uuid)
        : Component(name, node, uuid)
    {
        _layer = EComponentLayer::Layer2D;
    }

    void UIInputEventIntercept::OnAwake()
    {
        _node2d = dynamic_cast<Node2D *>(_node);
    }

    void UIInputEventIntercept::OnEnable()
    {
        if (_node2d)
        {
            _touchStartID = input->onNodeTouchStart(_node2d, [this](FNodeTouchEvent &event)
                                                   { this->_onTouchStart(event); }, this, true);

            _touchMoveID = input->onNodeTouchMove(_node2d, [this](FNodeTouchEvent &event)
                                                 { this->_onTouchMove(event); }, this, true);

            _touchEndID = input->onNodeTouchEnd(_node2d, [this](FNodeTouchEvent &event)
                                               { this->_onTouchEnd(event); }, this, true);
        }
    }

    void UIInputEventIntercept::Update(float deltaTime)
    {
    }

    void UIInputEventIntercept::LateUpdate(float deltaTime)
    {
    }

    void UIInputEventIntercept::OnDisable()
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

    void UIInputEventIntercept::OnDestroy()
    {
        OnDisable();
    }

    void UIInputEventIntercept::_onTouchStart(FNodeTouchEvent &event)
    {
        // LOGI("[Boo:UIInputEventIntercept]::Touch start event");
    }

    void UIInputEventIntercept::_onTouchMove(FNodeTouchEvent &event)
    {
        // LOGI("[Boo:UIInputEventIntercept]::Touch move event");
    }

    void UIInputEventIntercept::_onTouchEnd(FNodeTouchEvent &event)
    {
        // LOGI("[Boo:UIInputEventIntercept]::Touch end event");
    }

    UIInputEventIntercept::~UIInputEventIntercept(){
        this->_node2d=nullptr;
    }
}
