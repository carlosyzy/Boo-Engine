#pragma once
#include <string>
#include <filesystem>
#include <vector>
#include <cstdint>
#include "core/math/mat4.h"
namespace Boo
{
    /**
     * @brief 资源类型
     */
    enum class EAssetType:int
    {
        None,
        Texture,
        Audio,
        Font,
        Shader,
        Material,
        Scene,
        GLB,
        Skeleton,
        Mesh,
        BMFont,
        Json,
        Atlas,
        Animation,
    };
}
namespace Boo
{
    class AssetManager;
    class Asset
    {
    protected:
        /**
         * @brief 资产管理器
         */
        AssetManager *_manager;
        /**
         * @brief 资产UUID
         */
        std::string _uuid;
        /**
         * @brief 资源类型
         */
        EAssetType _type;
        /**
         *
         */
        std::string _name;
        /**
         * @brief 基于资产的路径
         * assets/下的路径
         */
        std::string _path;
        /**
         * @brief 是否永久加载
         */
        bool _isPerpetual = false;
    public:
        Asset(AssetManager *manager);
        /**
         * @brief 构造函数
         * @param path 资产路径
         * @param name 资产名
         */
        Asset(AssetManager *manager, std::string path,std::string name);
        /**
         * @brief 获取资源名
         */
        const std::string &getUuid();
        const std::string &getName();
        void setName(std::string name);
        const std::string &getPath();
        void setIsPerpetual(bool &isPerpetual);
        const bool &getIsPerpetual();
        virtual void destroy();
        ~Asset();
    };

} // namespace Boo
