#include "animation-manager.h"
#include "animation.h"
#include "core/private/object-datas.h"
#include <cmath>

namespace Boo
{
    AnimationManager::AnimationManager()
    {
    }

    AnimationManager::~AnimationManager()
    {
    }

    void AnimationManager::mount(Animation *animation)
    {
        _animations[animation->getUuid()] = animation;
    }

    void AnimationManager::unmount(Animation *animation)
    {
        _animations.erase(animation->getUuid());
    }

    void AnimationManager::update(float deltaTime)
    {
        if (!std::isfinite(deltaTime) || deltaTime < 0)
        {
            return;
        }
        const auto snapshot = _animations;
        for (const auto &[id, animation] : snapshot)
        {
            auto current = _animations.find(id);
            if (current == _animations.end() || current->second != animation)
            {
                continue;
            }
            auto alive = ObjectDatas::_components.find(id);
            if (alive == ObjectDatas::_components.end() || !alive->second)
            {
                _animations.erase(id);
                continue;
            }
            if (animation->getEnabledInHierarchy())
            {
                animation->advance(deltaTime);
            }
        }
    }
} // namespace Boo
