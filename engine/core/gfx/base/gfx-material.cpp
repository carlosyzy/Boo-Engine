#include "gfx-material.h"
#include "log.h"
#include "../gfx-device.h"
#include "./gfx-texture.h"
#include "./gfx-render-texture.h"

namespace BooGfx
{
    GfxMaterial::GfxMaterial(std::string uuid, GfxDevice *device)
    {
        this->_uuid = uuid;
        this->_device = device;
        this->_rendererState = {};
        this->_instanceBlocks = {};
        this->_propertyBlocks = {};
        this->_propertyData = {};
    }
    void GfxMaterial::create(GfxRendererLayer layer) //, GfxRendererType type, const std::string &vert, const std::string &frag
    {
        if (layer == GfxRendererLayer::_UI)
        {
            this->_rendererState.layer = GfxRendererLayer::_UI;
            this->_rendererState.type = GfxRendererType::_Transparent;
            this->_initUIInstanceDatas();
        }
        else if (layer == GfxRendererLayer::_3D)
        {
            this->_rendererState.layer = GfxRendererLayer::_3D;
            this->_rendererState.type = GfxRendererType::_Opaque;
            this->_init3DInstanceDatas();
        }
        else
        {
            this->_rendererState.geom = "nosupport";
        }
        this->_rendererState.vert = "";
        this->_rendererState.frag = "";
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::_initUIInstanceDatas()
    {
        // 世界矩阵
        GfxMaterialDataBlock worldMatrix = {};
        worldMatrix.type = GfxMaterialPropertyType::Mat4;
        worldMatrix.key = "worldMat4";
        worldMatrix.offset = 0;
        worldMatrix.size = sizeof(float) * 16;
        this->_instanceBlocks[worldMatrix.key] = worldMatrix;
        // 颜色
        GfxMaterialDataBlock color = {};
        color.type = GfxMaterialPropertyType::Vec4;
        color.key = "color";
        color.offset = sizeof(float) * 16;
        color.size = sizeof(float) * 4;
        this->_instanceBlocks[color.key] = color;
        // 纹理坐标
        GfxMaterialDataBlock atlasFrame = {};
        atlasFrame.type = GfxMaterialPropertyType::Vec4;
        atlasFrame.key = "atlasFrame";
        atlasFrame.offset = sizeof(float) * 20;
        atlasFrame.size = sizeof(float) * 9;
        this->_instanceBlocks[atlasFrame.key] = atlasFrame;

        size_t reservedSize = sizeof(float) * 16 + sizeof(float) * 4 + sizeof(float) * 8;
        this->_instanceData.resize(reservedSize);
        // LOGI("GfxMaterial::_initUIInstanceDatas: reservedSize = %d", (int)reservedSize);
        // memset 是 C/C++ 中的一个内存设置函数，用于将一块内存区域的所有字节设置为指定的值。
        memset(this->_instanceData.data(), 0, reservedSize);
        std::array<float, 16> _m = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f};
        this->setModelWorldMatrix(_m);
        this->setUIColor(1.0f, 1.0f, 1.0f, 1.0f);
        this->setUIAtlasFrame(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    void GfxMaterial::_init3DInstanceDatas()
    {
        // 世界矩阵
        GfxMaterialDataBlock worldMatrix = {};
        worldMatrix.type = GfxMaterialPropertyType::Mat4;
        worldMatrix.key = "worldMat4";
        worldMatrix.offset = 0;
        worldMatrix.size = sizeof(float) * 16; // 16 个 float 用于模型矩阵，
        this->_instanceBlocks[worldMatrix.key] = worldMatrix;
        GfxMaterialDataBlock worldMatrixIT = {};
        worldMatrixIT.type = GfxMaterialPropertyType::Mat4;
        worldMatrixIT.key = "transposeWorldMat4";
        worldMatrixIT.offset = sizeof(float) * 16;
        worldMatrixIT.size = sizeof(float) * 16;
        this->_instanceBlocks[worldMatrixIT.key] = worldMatrixIT;
        size_t reservedSize = sizeof(float) * 16 + sizeof(float) * 16;
        this->_instanceData.resize(reservedSize);
        // LOGI("GfxMaterial::_init3DInstanceDatas: reservedSize = %d", (int)reservedSize);
        // memset 是 C/C++ 中的一个内存设置函数，用于将一块内存区域的所有字节设置为指定的值。
        memset(this->_instanceData.data(), 0, reservedSize);
        std::array<float, 16> _m = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f};
        this->setModelWorldMatrix(_m);
        this->setModelWorldMatrixIT(_m);
    }
    GfxRendererLayer GfxMaterial::getLayer()
    {
        return this->_rendererState.layer;
    }
    void GfxMaterial::setRenderType(GfxRendererType type)
    {
        if (this->_rendererState.type == type)
        {
            return;
        }
        this->_rendererState.type = type;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setVertexShader(const std::string &vert)
    {
        if (this->_rendererState.vert == vert)
        {
            return;
        }
        this->_rendererState.vert = vert;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setFragmentShader(const std::string &frag)
    {
        if (this->_rendererState.frag == frag)
        {
            return;
        }
        this->_rendererState.frag = frag;
        this->_rendererStateKeyDirty = true;
    }

    void GfxMaterial::setProperties(const std::vector<GfxMaterialDataBlock> &properties)
    {
        std::vector<GfxMaterialDataBlock> _properties = properties;
        uint64_t offset = 0;
        this->_propertySize = 0;
        this->_propertyKey = "k:";
        for (auto &property : _properties)
        {
            if (property.type == GfxMaterialPropertyType::Int)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "I";
            }
            else if (property.type == GfxMaterialPropertyType::Float)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "F";
            }
            else if (property.type == GfxMaterialPropertyType::Vec2)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "2";
            }
            else if (property.type == GfxMaterialPropertyType::Vec3)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "3";
            }
            else if (property.type == GfxMaterialPropertyType::Vec4)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "4";
            }
            else if (property.type == GfxMaterialPropertyType::Mat4)
            {
                this->_addBytes(this->_propertyData, property.data, property.size);
                this->_propertyKey += "M";
            }
            property.offset = offset;
            this->_propertyBlocks[property.key] = property;
            this->_propertySize += property.size;
            offset += property.size;
        }
        this->_rendererState.pushConstantKey = this->_propertyKey;
        this->_rendererState.pushConstantSize = this->_propertySize;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setModelWorldMatrix(const std::array<float, 16> &modelWorldMatrix)
    {
        memcpy(this->_instanceData.data(), modelWorldMatrix.data(), sizeof(modelWorldMatrix));
        this->_instanceWorldMatrixData = modelWorldMatrix;
    }
    /**
     * @brief 设置模型世界矩阵的逆转置矩阵
     * @param modelWorldMatrixIT 模型世界矩阵的逆转置矩阵
     */
    void GfxMaterial::setModelWorldMatrixIT(const std::array<float, 16> &modelWorldMatrixIT)
    {
        if (this->_rendererState.layer != GfxRendererLayer::_3D)
        {
            return;
        }
        memcpy(this->_instanceData.data() + sizeof(float) * 16, modelWorldMatrixIT.data(), sizeof(modelWorldMatrixIT));
    }
    void GfxMaterial::setUIColor(const float r, const float g, const float b, const float a)
    {
        if (this->_rendererState.layer != GfxRendererLayer::_UI)
        {
            return;
        }
        float color[4] = {r, g, b, a};
        memcpy(this->_instanceData.data() + sizeof(float) * 16, color, sizeof(float) * 4);
        //// 查看数据
        // float* floatData = reinterpret_cast<float*>(this->_instanceData.data());
        // size_t count = this->_instanceData.size() / sizeof(float);

        // for (size_t i = 0; i < count; ++i) {
        //     std::cout << "mtl float[" << i << "] = " << std::setprecision(6)
        //         << floatData[i] << std::endl;
        // }
    }
    void GfxMaterial::setUIAtlasFrame(const float sourceX, const float sourceY, const float sourceWidth, const float sourceHeight, const float colorX, const float colorY, const float colorWidth, const float colorHeight)
    {
        if (this->_rendererState.layer != GfxRendererLayer::_UI)
        {
            return;
        }
        float atlasFrame[8] = {sourceX, sourceY, sourceWidth, sourceHeight, colorX, colorY, colorWidth, colorHeight};
        memcpy(this->_instanceData.data() + sizeof(float) * 20, atlasFrame, sizeof(atlasFrame));
    }

    void GfxMaterial::setTexture(const int index, GfxTexture *texture)
    {
        if (index > 9 || index < 0)
        {
            return;
        }
        this->_textures[index] = texture;
    }
    void GfxMaterial::setTexture(const int index, GfxRenderTexture *renderTexture)
    {
        if (!renderTexture)
        {
            return;
        }
        GfxTexture *colorTexure = renderTexture->getColorTexture();
        this->setTexture(index, colorTexure);
    }
    void GfxMaterial::setPropertyInt(const std::string &key, const int value)
    {
        memcpy(this->_propertyData.data() + this->_propertyBlocks[key].offset, &value, sizeof(int));
    }
    void GfxMaterial::setPropertyFloat(const std::string &key, const float value)
    {
        memcpy(this->_propertyData.data() + this->_propertyBlocks[key].offset, &value, sizeof(float));
    }
    void GfxMaterial::setPropertyVec2(const std::string &key, const float x, const float y)
    {
        float value[2] = {x, y};
        memcpy(this->_propertyData.data() + this->_propertyBlocks[key].offset, value, sizeof(float) * 2);
    }
    void GfxMaterial::setPropertyVec3(const std::string &key, const float x, const float y, const float z)
    {
        float value[3] = {x, y, z};
        memcpy(this->_propertyData.data() + this->_propertyBlocks[key].offset, value, sizeof(float) * 3);
    }
    void GfxMaterial::setPropertyVec4(const std::string &key, const float x, const float y, const float z, const float w)
    {
        float value[4] = {x, y, z, w};
        memcpy(this->_propertyData.data() + this->_propertyBlocks[key].offset, value, sizeof(float) * 4);
    }

    // 直接添加字节数据（最底层的方法）
    void GfxMaterial::_addBytes(std::vector<char> &_originData, const void *data, size_t size)
    {
        size_t oldSize = _originData.size();
        _originData.resize(oldSize + size);
        memcpy(_originData.data() + oldSize, data, size);
    }
    void GfxMaterial::setPolygonMode(GfxRendererStatePolygonMode polygonMode)
    {
        if (this->_rendererState.polygonMode == polygonMode)
        {
            return;
        }
        this->_rendererState.polygonMode = polygonMode;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setCullMode(GfxRendererStateCullMode cullMode)
    {
        if (this->_rendererState.cullMode == cullMode)
        {
            return;
        }
        this->_rendererState.cullMode = cullMode;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setDepthTest(int depthTest)
    {
        if (this->_rendererState.depthTest == depthTest)
        {
            return;
        }
        this->_rendererState.depthTest = depthTest;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setDepthWrite(int depthWrite)
    {
        if (this->_rendererState.depthWrite == depthWrite)
        {
            return;
        }
        this->_rendererState.depthWrite = depthWrite;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setDepthCompareOp(GfxRendererStateCompareOp depthCompareOp)
    {
        if (this->_rendererState.depthCompareOp == depthCompareOp)
        {
            return;
        }
        this->_rendererState.depthCompareOp = depthCompareOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilTest(int stencilTest)
    {
        if (this->_rendererState.stencilTest == stencilTest)
        {
            return;
        }
        this->_rendererState.stencilTest = stencilTest;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontCompareOp(GfxRendererStateCompareOp stencilFrontCompareOp)
    {
        if (this->_rendererState.stencilFrontCompareOp == stencilFrontCompareOp)
        {
            return;
        }
        this->_rendererState.stencilFrontCompareOp = stencilFrontCompareOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontFailOp(GfxRendererStateStencilOp stencilFrontFailOp)
    {
        if (this->_rendererState.stencilFrontFailOp == stencilFrontFailOp)
        {
            return;
        }
        this->_rendererState.stencilFrontFailOp = stencilFrontFailOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontDepthFailOp(GfxRendererStateStencilOp stencilFrontDepthFailOp)
    {
        if (this->_rendererState.stencilFrontDepthFailOp == stencilFrontDepthFailOp)
        {
            return;
        }
        this->_rendererState.stencilFrontDepthFailOp = stencilFrontDepthFailOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontPassOp(GfxRendererStateStencilOp stencilFrontPassOp)
    {
        if (this->_rendererState.stencilFrontPassOp == stencilFrontPassOp)
        {
            return;
        }
        this->_rendererState.stencilFrontPassOp = stencilFrontPassOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontCompareMask(uint32_t stencilFrontCompareMask)
    {
        if (this->_rendererState.stencilFrontCompareMask == stencilFrontCompareMask)
        {
            return;
        }
        this->_rendererState.stencilFrontCompareMask = stencilFrontCompareMask;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontWriteMask(uint32_t stencilFrontWriteMask)
    {
        if (this->_rendererState.stencilFrontWriteMask == stencilFrontWriteMask)
        {
            return;
        }
        this->_rendererState.stencilFrontWriteMask = stencilFrontWriteMask;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilFrontRreference(uint32_t stencilFrontRreference)
    {
        if (this->_rendererState.stencilFrontRreference == stencilFrontRreference)
        {
            return;
        }
        this->_rendererState.stencilFrontRreference = stencilFrontRreference;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackCompareOp(GfxRendererStateCompareOp stencilBackCompareOp)
    {
        if (this->_rendererState.stencilBackCompareOp == stencilBackCompareOp)
        {
            return;
        }
        this->_rendererState.stencilBackCompareOp = stencilBackCompareOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackFailOp(GfxRendererStateStencilOp stencilBackFailOp)
    {
        if (this->_rendererState.stencilBackFailOp == stencilBackFailOp)
        {
            return;
        }
        this->_rendererState.stencilBackFailOp = stencilBackFailOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackDepthFailOp(GfxRendererStateStencilOp stencilBackDepthFailOp)
    {
        if (this->_rendererState.stencilBackDepthFailOp == stencilBackDepthFailOp)
        {
            return;
        }
        this->_rendererState.stencilBackDepthFailOp = stencilBackDepthFailOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackPassOp(GfxRendererStateStencilOp stencilBackPassOp)
    {
        if (this->_rendererState.stencilBackPassOp == stencilBackPassOp)
        {
            return;
        }
        this->_rendererState.stencilBackPassOp = stencilBackPassOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackCompareMask(uint32_t stencilBackCompareMask)
    {
        if (this->_rendererState.stencilBackCompareMask == stencilBackCompareMask)
        {
            return;
        }
        this->_rendererState.stencilBackCompareMask = stencilBackCompareMask;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackWriteMask(uint32_t stencilBackWriteMask)
    {
        if (this->_rendererState.stencilBackWriteMask == stencilBackWriteMask)
        {
            return;
        }
        this->_rendererState.stencilBackWriteMask = stencilBackWriteMask;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setStencilBackRreference(uint32_t stencilBackRreference)
    {
        if (this->_rendererState.stencilBackRreference == stencilBackRreference)
        {
            return;
        }
        this->_rendererState.stencilBackRreference = stencilBackRreference;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setColorBlend(int colorBlend)
    {
        if (this->_rendererState.colorBlend == colorBlend)
        {
            return;
        }
        this->_rendererState.colorBlend = colorBlend;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setSrcColorBlendFactor(GfxRendererStateColorBlendFactor srcColorBlendFactor)
    {
        if (this->_rendererState.srcColorBlendFactor == srcColorBlendFactor)
        {
            return;
        }
        this->_rendererState.srcColorBlendFactor = srcColorBlendFactor;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setDstColorBlendFactor(GfxRendererStateColorBlendFactor dstColorBlendFactor)
    {
        if (this->_rendererState.dstColorBlendFactor == dstColorBlendFactor)
        {
            return;
        }
        this->_rendererState.dstColorBlendFactor = dstColorBlendFactor;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setColorBlendOp(GfxRendererStateColorBlendOp colorBlendOp)
    {
        if (this->_rendererState.colorBlendOp == colorBlendOp)
        {
            return;
        }
        this->_rendererState.colorBlendOp = colorBlendOp;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setSrcAlphaBlendFactor(GfxRendererStateColorBlendFactor srcAlphaBlendFactor)
    {
        if (this->_rendererState.srcAlphaBlendFactor == srcAlphaBlendFactor)
        {
            return;
        }
        this->_rendererState.srcAlphaBlendFactor = srcAlphaBlendFactor;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setDstAlphaBlendFactor(GfxRendererStateColorBlendFactor dstAlphaBlendFactor)
    {
        if (this->_rendererState.dstAlphaBlendFactor == dstAlphaBlendFactor)
        {
            return;
        }
        this->_rendererState.dstAlphaBlendFactor = dstAlphaBlendFactor;
        this->_rendererStateKeyDirty = true;
    }
    void GfxMaterial::setAlphaBlendOp(GfxRendererStateColorBlendOp alphaBlendOp)
    {
        if (this->_rendererState.alphaBlendOp == alphaBlendOp)
        {
            return;
        }
        this->_rendererState.alphaBlendOp = alphaBlendOp;
        this->_rendererStateKeyDirty = true;
    }
    /**
     * @brief 比较材质是否相等
     *
     * @param material
     * @return true
     * @return false
     */
    bool GfxMaterial::equals(GfxMaterial *material)
    {
        if (material == nullptr)
        {
            return false;
        }
        // Pose contents are per instance; only the layout/length affects batching.
        if (getSkinDataSizeBytes() != material->getSkinDataSizeBytes())
        {
            return false;
        }
        if (this == material)
        {
            return true;
        }
        if (this->getRendererStateKey() != material->getRendererStateKey())
        {
            return false;
        }
        if (this->_propertyData != material->_propertyData)
        {
            return false;
        }
        for (int i = 0; i < this->_textures.size(); i++)
        {
            if (this->_textures[i] != material->_textures[i])
            {
                return false;
            }
        }

        return true;
    }
    const std::string &GfxMaterial::getUuid() const
    {
        return this->_uuid;
    }
    const GfxRendererState &GfxMaterial::getRendererState() 
    {
        if (this->_rendererStateKeyDirty)
        {
            this->_rendererStateKey = this->_rendererState.generateKey();
            this->_rendererStateKeyDirty = false;
        }
        return this->_rendererState;
    }
    const std::vector<char> &GfxMaterial::getInstanceData() const
    {
        return this->_instanceData;
    }
    const std::string &GfxMaterial::getRendererStateKey()
    {
        if (this->_rendererStateKeyDirty)
        {
            this->_rendererStateKey = this->_rendererState.generateKey();
            this->_rendererStateKeyDirty = false;
        }
        return this->_rendererStateKey;
    }
    const std::array<float, 16> &GfxMaterial::getInstanceWorldMatrixData() const
    {
        return this->_instanceWorldMatrixData;
    }
    const std::vector<char> &GfxMaterial::getPropertyData() const
    {
        return this->_propertyData;
    }
    const std::array<GfxTexture *, 10> &GfxMaterial::getTextures() const
    {
        return this->_textures;
    }
    void GfxMaterial::destroy()
    {
    }
    GfxMaterial::~GfxMaterial()
    {
    }

    void GfxMaterial::setSkinMatrices(const std::vector<std::array<float,16>>& matrices)
    {
        _skinMatrices = matrices;
    }

    const std::vector<std::array<float,16>>& GfxMaterial::getSkinMatrices() const
    {
        return _skinMatrices;
    }

    void GfxMaterial::clearSkinData()
    {
        _skinMatrices.clear();
    }

    size_t GfxMaterial::getSkinDataSizeBytes() const
    {
        return _skinMatrices.size() * sizeof(std::array<float, 16>);
    }

}
