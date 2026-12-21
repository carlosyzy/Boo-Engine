# animation-asset

[源码](../../../../engine/core/asset/animation-asset.h)

```cpp
#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <array>
#include "core/util/json-util.h"
#include "core/asset/asset.h"

namespace Boo
{
    class AssetManager;

    struct FAnimationSampler
    {
        std::vector<float> times;
        std::vector<float> values;
        std::string interpolation = "LINEAR";
        bool sample(float time, int components, bool rotation, std::array<float, 4> &result) const;
    };

    /**
     * 动画通道
     */
    struct FAnimationChannel
    {
        std::string path;
        FAnimationSampler position;
        FAnimationSampler rotation;
        FAnimationSampler scale;
        FAnimationSampler weight;
    };

    class AnimationAsset : public Asset
    {
    private:
        std::vector<FAnimationChannel> _channels;

    protected:
    public:
        AnimationAsset(AssetManager *manager);
        AnimationAsset(AssetManager *manager, std::string path, std::string name);
        void create(const std::vector<FAnimationChannel> &channels);

        const std::vector<FAnimationChannel> &getChannels() const;

        void destroy() override;

        ~AnimationAsset();
    };

} // namespace Boo
```

由 GLBAsset 导入，AnimationAsset 用于 Animation；SkeletonAsset 用于 SkinnedMeshRenderer。业务不调用生命周期内部函数。
