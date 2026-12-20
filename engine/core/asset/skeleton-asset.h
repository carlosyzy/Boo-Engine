#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include "core/util/json-util.h"
#include "core/asset/asset.h"
#include "core/math/mat4.h"

namespace Boo
{
    class AssetManager;

    struct FSkeletonJoint
    {
        // size_t originalIndex;
        std::string name;
        std::string path;
        Mat4 inverseBindMatrix;
    };

    class SkeletonAsset : public Asset
    {
    private:
        std::vector<FSkeletonJoint> _joints;

    protected:
    public:
        SkeletonAsset(AssetManager *manager);
        SkeletonAsset(AssetManager *manager, std::string path, std::string name);
        void create(const std::vector<FSkeletonJoint> &joints);
        const std::vector<FSkeletonJoint> &getJoints() const;
        void destroy() override;

        ~SkeletonAsset();
    };

} // namespace Boo