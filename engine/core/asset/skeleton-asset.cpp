#include "skeleton-asset.h"
#include "asset-manager.h"
namespace Boo
{
    SkeletonAsset::SkeletonAsset(AssetManager *manager): Asset(manager), _joints({})
    {
        this->_type = EAssetType::Skeleton;
    }
    SkeletonAsset::SkeletonAsset(AssetManager *manager, std::string path, std::string name): Asset(manager, path, name), _joints({})
    {
        this->_type = EAssetType::Skeleton;
    }
    void SkeletonAsset::create(const std::vector<FSkeletonJoint> &joints)
    {
        this->_joints = joints;
    }
    const std::vector<FSkeletonJoint>& SkeletonAsset::getJoints() const
    {
        return this->_joints;
    }
    void SkeletonAsset::destroy()
    {
        this->_joints.clear();
    }
    

    SkeletonAsset::~SkeletonAsset()
    {

    }

}