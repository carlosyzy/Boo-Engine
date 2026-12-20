#pragma once
#include "core/component/component.h"
#include "core/component/component-register.h"
#include "core/asset/animation-asset.h"
#include "core/math/vec3.h"
#include "core/math/quat.h"
#include <map>

namespace Boo
{
    class Node;
    class AnimationManager;
    enum class EAnimationState
    {
        Stopped,
        Playing,
        Paused
    };
    enum class EAnimationWrapMode
    {
        Once,
        Loop,
        PingPong,
        ClampForever
    };

    class Animation final : public Component
    {
        friend class AnimationManager;

        struct Target
        {
            Node *node;
            std::string uuid;
            Vec3 position;
            Vec3 scale;
            Quat rotation;
            unsigned properties = 0;
        };

        struct Binding
        {
            size_t target;
            const FAnimationChannel *channel;
        };

        std::map<std::string, AnimationAsset *> _clips;
        // 缓存目标节点及动画开始前的基础变换。
        std::vector<Target> _targets;
        std::vector<Binding> _bindings;
        // 为空时使用组件所在节点作为查找入口。
        Node *_bindingRoot = nullptr;
        std::string _rootUuid;
        std::string _current;
        EAnimationState _state = EAnimationState::Stopped;
        EAnimationWrapMode _wrap = EAnimationWrapMode::Loop;
        double _phase = 0;
        double _time = 0;
        double _duration = 0;
        float _speed = 1;
        bool _bindingDirty = true;
        bool bind();
        void apply();
        void advance(float deltaTime);
        void restorePose();

    public:
        using Component::Component;
        bool addClip(const std::string &name, AnimationAsset *asset);
        void removeClip(const std::string &name);
        AnimationAsset *getClip(const std::string &name) const;
        bool play(const std::string &name);
        void pause();
        void resume();
        void stop();
        void resetPose();
        bool setTime(double time);
        void setSpeed(float speed);
        void setWrapMode(EAnimationWrapMode mode);
        void setBindingRoot(Node *node);
        Node *getBindingRoot() const;
        void rebind();

        bool isPlaying() const;

        EAnimationState getState() const;

        double getTime() const;

        double getDuration() const;

        const std::string &getCurrentClip() const;

        void OnAwake() override;

        void OnEnable() override;

        void Update(float) override;

        void LateUpdate(float) override;

        void OnDisable() override;
        void OnDestroy() override;
    };
    REGISTER_COMPONENT(Animation, "Node animation player")
} // namespace Boo
