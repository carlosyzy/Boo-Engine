#pragma once
#include "asset.h"
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>
#include "core/util/json-util.h"
#include "core/gfx/base/gfx-material.h"
namespace BooGfx
{
    class GfxMaterial;
    class GfxRenderTexture;
}
namespace Boo{
    /**
     * @brief 渲染器层
     */
    enum class ERendererLayer:int
    {
        /**
         * @brief 无渲染器层
         */
        None = -1,
        /**
         * @brief ui渲染器层
         */
        UI = 0,
        /**
         * @brief 模型渲染器层
         */
        Model = 1,
    };
    /**
     * @brief 渲染器类型
     */
    enum class ERendererType:int
    {
        /**
         * @brief 无渲染器类型
         */
        None = -1,
        /**
         * @brief 不透明渲染器类型
         */
        Opaque = 0,
        /**
         * @brief 透明渲染器类型
         */
        Transparent = 1,
    };
    /**
     * @brief 剔除模式
     */
    enum class ERendererCullMode:int
    {
        /**
         * @brief 无剔除
         */
        None = 0,
        /**
         * @brief 顺时针剔除
         */
        Front = 1,
        /**
         * @brief 逆时针剔除
         */
        Back = 2,
    };
}


namespace Boo
{
    class TextureAsset;
    class ShaderAsset;
    class AssetManager;
    class MaterialAsset : public Asset
    {
    private:
        json _originData;
        ERendererLayer _layer;
        BooGfx::GfxMaterial *_gfxMaterial;
        std::vector<BooGfx::GfxMaterialDataBlock> _properties;
        std::vector<std::string> _textureNames;
        std::vector<TextureAsset *> _textures;
        void _parse(const json &materialData);
        void _parseRendererState();
        void _parseProperties();
        void _parseTextures();
    public:
        MaterialAsset(AssetManager *manager);
        MaterialAsset(AssetManager *manager, std::string path, std::string name);
        /**
         * @brief 创建材质资产
         * @param materialData 材质数据
         */
        void create(const json &materialData);
        void create(MaterialAsset *mtl);
        void sync(MaterialAsset *mtl);

        const json &getOriginData();
        void setRenderType(ERendererType renderType);
        void setVertexShader(ShaderAsset *vertex);
        void setFragmentShader(ShaderAsset *fragment);
        void setVertexShader(const std::string &vert);
        void setFragmentShader(const std::string &frag);

        /**
         * @brief 更新模型矩阵
         * @param modelMatrix 模型矩阵
         */
        // Runtime instance data; empty matrices disable skinning.
        void setSkinMatrices(const std::vector<std::array<float, 16>> &matrices);
        void clearSkinData();
        void setModelWorldMatrix(const std::array<float, 16> &modelMatrix);
        /**
         * @brief 更新模型世界矩阵的逆转置矩阵
         * @param modelMatrixIT 模型世界矩阵的逆转置矩阵
         */
        void setModelWorldMatrixIT(const std::array<float, 16> &modelMatrixIT);
        void setUIColor(float r, float g, float b, float w);
        void setUIAtlasFrame(float &sourceX, float &sourceY, float &sourceWidth, float &sourceHeight, float &colorX, float &colorY, float &colorWidth, float &colorHeight);
        void setTexture(const std::string &texturePath);
        void setTexture(TextureAsset *texture);
        void setTexture(const std::string &name, const std::string &path);
        void setTexture(const std::string &name, TextureAsset *texture);
        const std::vector<TextureAsset *> &getTextures();

        void setRenderTexture(BooGfx::GfxRenderTexture *renderTexture);
        void setRenderTexture(const std::string &name, BooGfx::GfxRenderTexture *renderTexture);
        void setProperty(const std::string &name, const std::string &type, const json &value);
        void setProperty(const std::string &name, int value);
        void setProperty(const std::string &name, float value);
        void setProperty(const std::string &name, float x, float y);
        void setProperty(const std::string &name, float x, float y, float z);
        void setProperty(const std::string &name, float x, float y, float z, float w);

        /**
         * @brief 设置剔除模式
         * @param cullMode 剔除模式
         */
        void setCullMode(ERendererCullMode cullMode);
        /**
         * @brief 获取图形材质
         * @return GfxMaterial* 图形材质
         */
        BooGfx::GfxMaterial *getGfxMaterial();
        /**
         * @brief 创建图形资源
         * 参数 宏定义
         */
        virtual void destroy() override;
        ~MaterialAsset();
    };

} // namespace Boo
