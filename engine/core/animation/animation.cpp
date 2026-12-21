#include "animation.h"
#include "animation-manager.h"
#include "core/scene/node.h"
#include "core/private/object-datas.h"
#include "log.h"
#include "boo.h"
#include <algorithm>
#include <cmath>

namespace Boo
{
    namespace
    {
        bool nodeAlive(const std::string &uuid)
        {
            auto found = ObjectDatas::_nodes.find(uuid);
            return found != ObjectDatas::_nodes.end() && found->second != 0;
        }
    } // namespace

    bool Animation::addClip(const std::string &name, AnimationAsset *asset)
    {
        if (name.empty() || !asset)
        {
            return false;
        }
        // Validate at registration, before changing the live clip table.
        for (const auto &channel : asset->getChannels())
        {
            auto valid = [](const FAnimationSampler &sampler, size_t components)
            {
                if (sampler.times.empty())
                {
                    return sampler.values.empty();
                }
                if (sampler.interpolation != "LINEAR" && sampler.interpolation != "STEP" &&
                    sampler.interpolation != "CUBICSPLINE")
                {
                    return false;
                }
                const size_t multiplier = sampler.interpolation == "CUBICSPLINE" ? 3 : 1;
                if (sampler.values.size() != sampler.times.size() * components * multiplier)
                {
                    return false;
                }
                for (size_t i = 0; i < sampler.times.size(); ++i)
                {
                    if (!std::isfinite(sampler.times[i]) || sampler.times[i] < 0 ||
                        (i && sampler.times[i] <= sampler.times[i - 1]))
                    {
                        return false;
                    }
                }
                for (float value : sampler.values)
                {
                    if (!std::isfinite(value))
                    {
                        return false;
                    }
                }
                return true;
            };
            if (!valid(channel.position, 3) || !valid(channel.rotation, 4) ||
                !valid(channel.scale, 3))
            {
                return false;
            }
            // Morph weights require a mesh property writer. Reject rather than silently ignore.
            if (!channel.weight.times.empty())
            {
                return false;
            }
        }
        _clips[name] = asset;
        _bindingDirty = true;
        return true;
    }

    AnimationAsset *Animation::getClip(const std::string &name) const
    {
        auto clip = _clips.find(name);
        return clip == _clips.end() ? nullptr : clip->second;
    }

    void Animation::removeClip(const std::string &name)
    {
        if (_current == name)
        {
            stop();
            _current.clear();
            _bindings.clear();
        }
        _clips.erase(name);
    }

    Node *Animation::getBindingRoot() const
    {
        return _bindingRoot ? _bindingRoot : _node;
    }

    void Animation::setBindingRoot(Node *node)
    {
        restorePose();
        _bindingRoot = node;
        _rootUuid = node ? node->getUuid() : std::string();
        _targets.clear();
        _bindings.clear();
        _bindingDirty = true;
    }

    void Animation::rebind()
    {
        restorePose();
        _targets.clear();
        _bindings.clear();
        _bindingDirty = true;
    }

    void Animation::restorePose()
    {
        for (const auto &target : _targets)
        {
            if (!nodeAlive(target.uuid))
            {
                continue;
            }
            if (target.properties & 1)
            {
                target.node->setPosition(target.position.getX(), target.position.getY(),
                                         target.position.getZ());
            }
            if (target.properties & 2)
            {
                target.node->setRotation(target.rotation.getX(), target.rotation.getY(),
                                         target.rotation.getZ(), target.rotation.getW());
            }
            if (target.properties & 4)
            {
                target.node->setScale(target.scale.getX(), target.scale.getY(),
                                      target.scale.getZ());
            }
        }
    }

    bool Animation::bind()
    {
        auto clip = _clips.find(_current);
        if (clip == _clips.end())
        {
            return false;
        }
        if (_bindingRoot && !nodeAlive(_rootUuid))
        {
            return false;
        }
        Node *root = getBindingRoot();
        auto resolve = [root](const std::string &path) -> Node *
        {
            if (path.empty() || path == ".")
            {
                return root;
            }
            Node *node = root;
            size_t begin = 0;
            const size_t firstEnd = path.find('/');
            if (path.substr(0, firstEnd) == root->getName())
            {
                if (firstEnd == std::string::npos)
                {
                    return root;
                }
                begin = firstEnd + 1;
            }
            while (begin < path.size())
            {
                const size_t end = path.find('/', begin);
                const std::string part =
                    path.substr(begin, end == std::string::npos ? end : end - begin);
                Node *match = nullptr;
                for (auto *child : node->getChildren())
                {
                    if (child->getName() != part)
                    {
                        continue;
                    }
                    if (match)
                    {
                        return nullptr;
                    }
                    match = child;
                }
                if (!match || part.empty())
                {
                    return nullptr;
                }
                node = match;
                if (end == std::string::npos)
                {
                    return node;
                }
                begin = end + 1;
            }
            return nullptr;
        };
        std::vector<Binding> bindings;
        double duration = 0;
        std::map<std::string, unsigned> written;
        for (const auto &channel : clip->second->getChannels())
        {
            Node *node = resolve(channel.path);
            if (!node)
            {
                LOGE("Animation: target missing or ambiguous: %s", channel.path.c_str());
                return false;
            }
            unsigned mask = (!channel.position.times.empty() ? 1 : 0) |
                            (!channel.rotation.times.empty() ? 2 : 0) |
                            (!channel.scale.times.empty() ? 4 : 0);
            auto &previous = written[node->getUuid()];
            if (previous & mask)
            {
                LOGE("Animation: duplicate target property");
                return false;
            }
            previous |= mask;
            size_t index = 0;
            while (index < _targets.size() && _targets[index].uuid != node->getUuid())
            {
                ++index;
            }
            if (index == _targets.size())
            {
                _targets.push_back({node, node->getUuid(), node->getPosition(), node->getScale(),
                                    node->getRotation()});
            }
            _targets[index].properties |= mask;
            bindings.push_back({index, &channel});
            for (const auto *sampler : {&channel.position, &channel.rotation, &channel.scale})
            {
                if (!sampler->times.empty())
                {
                    duration = std::max(duration, double(sampler->times.back()));
                }
            }
        }
        _bindings = std::move(bindings);
        _duration = duration;
        _bindingDirty = false;
        return !_bindings.empty();
    }

    void Animation::apply()
    {
        if (_bindingDirty && !bind())
        {
            _state = EAnimationState::Stopped;
            return;
        }
        for (const auto &binding : _bindings)
        {
            const auto &target = _targets[binding.target];
            if (!nodeAlive(target.uuid))
            {
                _bindingDirty = true;
                _state = EAnimationState::Stopped;
                return;
            }
            const auto &channel = *binding.channel;
            std::array<float, 4> value{};
            if (channel.position.sample(float(_time), 3, false, value))
            {
                target.node->setPosition(value[0], value[1], value[2]);
            }
            if (channel.rotation.sample(float(_time), 4, true, value))
            {
                target.node->setRotation(value[0], value[1], value[2], value[3]);
            }
            if (channel.scale.sample(float(_time), 3, false, value))
            {
                target.node->setScale(value[0], value[1], value[2]);
            }
        }
    }

    bool Animation::play(const std::string &name)
    {
        if (!_clips.count(name))
        {
            return false;
        }
        restorePose();
        _current = name;
        _bindingDirty = true;
        _bindings.clear();
        if (!bind())
        {
            _state = EAnimationState::Stopped;
            return false;
        }
        _phase = _time = _speed < 0 ? _duration : 0;
        _state = EAnimationState::Playing;
        apply();
        return true;
    }

    void Animation::pause()
    {
        if (isPlaying())
        {
            _state = EAnimationState::Paused;
        }
    }

    void Animation::resume()
    {
        if (_state == EAnimationState::Paused)
        {
            _state = EAnimationState::Playing;
        }
    }

    void Animation::stop()
    {
        _state = EAnimationState::Stopped;
        _phase = _time = 0;
    }

    void Animation::resetPose()
    {
        stop();
        restorePose();
    }

    bool Animation::setTime(double time)
    {
        if (!std::isfinite(time) || _current.empty())
        {
            return false;
        }
        if (_bindingDirty && !bind())
        {
            return false;
        }
        _phase = _time = std::clamp(time, 0.0, _duration);
        apply();
        return true;
    }

    void Animation::setSpeed(float speed)
    {
        if (std::isfinite(speed))
        {
            _speed = speed;
        }
    }

    void Animation::setWrapMode(EAnimationWrapMode mode)
    {
        _wrap = mode;
        _phase = _time;
    }

    void Animation::advance(float deltaTime)
    {
        if (!isPlaying())
        {
            return;
        }
        if (_bindingDirty && !bind())
        {
            stop();
            return;
        }
        if (_duration <= 0)
        {
            _time = 0;
            apply();
            _state = EAnimationState::Stopped;
            return;
        }
        _phase += double(deltaTime) * _speed;
        if (_wrap == EAnimationWrapMode::Loop || _wrap == EAnimationWrapMode::PingPong)
        {
            const double period = _wrap == EAnimationWrapMode::Loop ? _duration : _duration * 2;
            _phase = std::fmod(_phase, period);
            if (_phase < 0)
            {
                _phase += period;
            }
            _time = _phase > _duration ? period - _phase : _phase;
        }
        else
        {
            _time = std::clamp(_phase, 0.0, _duration);
            if ((_speed > 0 && _phase >= _duration) || (_speed < 0 && _phase <= 0))
            {
                _state = _wrap == EAnimationWrapMode::Once ? EAnimationState::Stopped
                                                           : EAnimationState::Paused;
            }
        }
        apply();
    }

    void Animation::OnEnable()
    {
        animationManager->mount(this);
    }

    void Animation::OnDisable()
    {
        animationManager->unmount(this);
    }

    void Animation::OnDestroy()
    {
        animationManager->unmount(this);
        _bindings.clear();
        _targets.clear();
        _clips.clear();
    }

    bool Animation::isPlaying() const
    {
        return _state == EAnimationState::Playing;
    }

    EAnimationState Animation::getState() const
    {
        return _state;
    }

    double Animation::getTime() const
    {
        return _time;
    }

    double Animation::getDuration() const
    {
        return _duration;
    }

    const std::string &Animation::getCurrentClip() const
    {
        return _current;
    }

    void Animation::OnAwake()
    {

    }

    void Animation::Update(float)
    {

    }

    void Animation::LateUpdate(float)
    {

    }

} // namespace Boo
