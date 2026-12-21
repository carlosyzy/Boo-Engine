#pragma once
#include <map>
#include <string>

namespace Boo
{
    class Animation;
    class AnimationManager
    {
        std::map<std::string, Animation *> _animations;

    public:
        AnimationManager();
        ~AnimationManager() ;
        void mount(Animation *animation);
        void unmount(Animation *animation);
        void update(float deltaTime);
    };
} // namespace Boo
