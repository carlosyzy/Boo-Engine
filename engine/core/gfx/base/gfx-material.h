#pragma once
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdint>
#include <array>
#include "gfx-type.h"
namespace BooGfx
{
    enum class GfxMaterialPropertyType
    {
        Int,
        Float,
        Vec2,
        Vec3,
        Vec4,
        Mat4
    };
    struct GfxMaterialDataBlock
    {
        GfxMaterialPropertyType type;
        std::string key;
        size_t offset; // 相对于HEADER的偏移
        size_t size;
        void *data;
    };
    class GfxDevice;
    class GfxTexture;
    class GfxRenderTexture;
    class GfxMaterial
    {
    private:
        std::string _uuid;
        GfxDevice *_device = nullptr;
        GfxRendererState _rendererState;
        bool _rendererStateKeyDirty = false;
        std::string _rendererStateKey;
        /**
         * 实例数据
         */
        std::unordered_map<std::string, GfxMaterialDataBlock> _instanceBlocks;
        std::vector<char> _instanceData;
        std::array<float, 16> _instanceWorldMatrixData;
        /**
         * 存储SSBO数据的缓冲区
         * 暂时不用,后续主要存储每个实例单独的数据
         */
        std::vector<char> _storageData;
        // Empty by default: bind a zero header and bypass skinning.
        std::vector<std::array<float,16>> _skinMatrices{};

        /**
         * @brief 自定义属性
         */
        std::unordered_map<std::string, GfxMaterialDataBlock> _propertyBlocks;
        std::vector<char> _propertyData;
        uint64_t _propertySize = 0;
        std::string _propertyKey = "";

        // 纹理，默认纹理绑定数量10
        std::array<GfxTexture *, 10> _textures{nullptr};

        void _initUIInstanceDatas();
        void _init3DInstanceDatas();
        void _addBytes(std::vector<char> &_originData, const void *data, size_t size);

    public:
        GfxMaterial(std::string uuid, GfxDevice *device);
        void create(GfxRendererLayer layer); // const GfxRendererType type, const std::string &vert, const std::string &frag
        void setRenderType(GfxRendererType type);
        void setVertexShader(const std::string &vert);
        void setFragmentShader(const std::string &frag);
        void setProperties(const std::vector<GfxMaterialDataBlock> &properties);
        void setPolygonMode(GfxRendererStatePolygonMode polygonMode);
        void setCullMode(GfxRendererStateCullMode cullMode);
        void setDepthTest(int depthTest);
        void setDepthWrite(int depthWrite);
        void setDepthCompareOp(GfxRendererStateCompareOp depthCompareOp);
        void setStencilTest(int stencilTest);
        void setStencilFrontCompareOp(GfxRendererStateCompareOp stencilFrontCompareOp);
        void setStencilFrontFailOp(GfxRendererStateStencilOp stencilFrontFailOp);
        void setStencilFrontDepthFailOp(GfxRendererStateStencilOp stencilFrontDepthFailOp);
        void setStencilFrontPassOp(GfxRendererStateStencilOp stencilFrontPassOp);
        void setStencilFrontCompareMask(uint32_t stencilFrontCompareMask);
        void setStencilFrontWriteMask(uint32_t stencilFrontWriteMask);
        void setStencilFrontRreference(uint32_t stencilFrontRreference);
        void setStencilBackCompareOp(GfxRendererStateCompareOp stencilBackCompareOp);
        void setStencilBackFailOp(GfxRendererStateStencilOp stencilBackFailOp);
        void setStencilBackDepthFailOp(GfxRendererStateStencilOp stencilBackDepthFailOp);
        void setStencilBackPassOp(GfxRendererStateStencilOp stencilBackPassOp);
        void setStencilBackCompareMask(uint32_t stencilBackCompareMask);
        void setStencilBackWriteMask(uint32_t stencilBackWriteMask);
        void setStencilBackRreference(uint32_t stencilBackRreference);
        void setColorBlend(int colorBlend);
        void setSrcColorBlendFactor(GfxRendererStateColorBlendFactor srcColorBlendFactor);
        void setDstColorBlendFactor(GfxRendererStateColorBlendFactor dstColorBlendFactor);
        void setColorBlendOp(GfxRendererStateColorBlendOp colorBlendOp);
        void setSrcAlphaBlendFactor(GfxRendererStateColorBlendFactor srcAlphaBlendFactor);
        void setDstAlphaBlendFactor(GfxRendererStateColorBlendFactor dstAlphaBlendFactor);
        void setAlphaBlendOp(GfxRendererStateColorBlendOp alphaBlendOp);

        void setSkinMatrices(const std::vector<std::array<float,16>>& matrices);
        const std::vector<std::array<float,16>>& getSkinMatrices() const;
        void clearSkinData();
        size_t getSkinDataSizeBytes() const;
        void setModelWorldMatrix(const std::array<float, 16> &modelWorldMatrix);
        void setModelWorldMatrixIT(const std::array<float, 16> &modelWorldMatrixIT);
        void setTexture(const int index, GfxTexture *texture);
        void setTexture(const int index, GfxRenderTexture *texture);
        void setUIColor(const float r, const float g, const float b, const float a);
        void setUIAtlasFrame(const float sourceX, const float sourceY, const float sourceWidth, const float sourceHeight, float colorX, float colorY, float colorWidth, float colorHeight);
        void setPropertyInt(const std::string &key, const int value);
        void setPropertyFloat(const std::string &key, const float value);
        void setPropertyVec2(const std::string &key, const float x, const float y);
        void setPropertyVec3(const std::string &key, const float x, const float y, const float z);
        void setPropertyVec4(const std::string &key, const float x, const float y, const float z, const float w);
        /**
         * @brief 比较材质是否相等
         *
         * @param material
         * @return true
         * @return false
         */
        bool equals(GfxMaterial *material);
        GfxRendererLayer getLayer();
        const GfxRendererState &getRendererState();
        const std::string &getRendererStateKey();
        const std::vector<char> &getInstanceData() const;
        const std::array<float, 16> &getInstanceWorldMatrixData() const;
        const std::vector<char> &getPropertyData() const;
        const std::array<GfxTexture *, 10> &getTextures() const;
        const std::string &getUuid() const;
        void destroy();
        ~GfxMaterial();
    };
}
