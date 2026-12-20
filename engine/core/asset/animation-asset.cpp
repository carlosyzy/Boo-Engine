#include "animation-asset.h"
#include "asset-manager.h"
#include <algorithm>
#include <cmath>

namespace Boo
{
    bool FAnimationSampler::sample(float time, int components, bool rotation,
                                   std::array<float, 4> &result) const
    {
        if (times.empty() || components < 1 || components > 4 || (rotation && components != 4))
        {
            return false;
        }
        const bool cubic = interpolation == "CUBICSPLINE";
        const size_t stride = size_t(components) * (cubic ? 3 : 1);
        if (values.size() != times.size() * stride)
        {
            return false;
        }
        auto next = std::upper_bound(times.begin(), times.end(), time);
        const size_t a = next == times.begin() ? 0 : size_t(next - times.begin() - 1);
        const size_t b = std::min(a + 1, times.size() - 1);
        const float dt = times[b] - times[a];
        const float u = a == b || dt <= 0 || interpolation == "STEP"
                            ? 0.f
                            : std::clamp((time - times[a]) / dt, 0.f, 1.f);
        const size_t valueOffset = cubic ? components : 0;
        std::array<float, 4> p{}, q{};
        for (int k = 0; k < components; ++k)
        {
            p[k] = values[a * stride + valueOffset + k];
            q[k] = values[b * stride + valueOffset + k];
        }
        auto normalize = [](std::array<float, 4> &value)
        {
            float length = 0;
            for (float x : value)
            {
                length += x * x;
            }
            if (!std::isfinite(length) || length < 1e-12f)
            {
                return false;
            }
            for (float &x : value)
            {
                x /= std::sqrt(length);
            }
            return true;
        };
        if (cubic)
        {
            const float u2 = u * u, u3 = u2 * u;
            for (int k = 0; k < components; ++k)
            {
                const float outTangent = values[a * stride + 2 * components + k];
                const float inTangent = values[b * stride + k];
                result[k] = (2 * u3 - 3 * u2 + 1) * p[k] + (u3 - 2 * u2 + u) * dt * outTangent +
                            (-2 * u3 + 3 * u2) * q[k] + (u3 - u2) * dt * inTangent;
            }
        }
        else if (rotation)
        {
            if (!normalize(p) || !normalize(q))
            {
                return false;
            }
            float dot = 0;
            for (int k = 0; k < 4; ++k)
            {
                dot += p[k] * q[k];
            }
            if (dot < 0)
            {
                dot = -dot;
                for (float &x : q)
                {
                    x = -x;
                }
            }
            float left = 1 - u, right = u;
            if (dot < .9995f)
            {
                const float angle = std::acos(std::clamp(dot, 0.f, 1.f));
                left = std::sin((1 - u) * angle) / std::sin(angle);
                right = std::sin(u * angle) / std::sin(angle);
            }
            for (int k = 0; k < 4; ++k)
            {
                result[k] = left * p[k] + right * q[k];
            }
        }
        else
        {
            for (int k = 0; k < components; ++k)
            {
                result[k] = p[k] + u * (q[k] - p[k]);
            }
        }
        if (rotation)
        {
            return normalize(result);
        }
        for (int k = 0; k < components; ++k)
        {
            if (!std::isfinite(result[k]))
            {
                return false;
            }
        }
        return true;
    }

    AnimationAsset::AnimationAsset(AssetManager *manager) : Asset(manager), _channels({})
    {
        this->_type = EAssetType::Animation;
    }

    AnimationAsset::AnimationAsset(AssetManager *manager, std::string path, std::string name)
        : Asset(manager, path, name), _channels({})
    {
        this->_type = EAssetType::Animation;
    }

    void AnimationAsset::create(const std::vector<FAnimationChannel> &channels)
    {
        this->_channels = channels;
    }

    void AnimationAsset::destroy()
    {
        _channels.clear();
    }


    const std::vector<FAnimationChannel> &AnimationAsset::getChannels() const
    {
        return _channels;
    }

    AnimationAsset::~AnimationAsset()
    {

    }

} // namespace Boo