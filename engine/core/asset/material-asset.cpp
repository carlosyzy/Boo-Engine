#include "material-asset.h"
#include "log.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
#include "core/asset/shader-asset.h"
#include "core/util/uuid-util.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-render-texture.h"

namespace Boo
{
    MaterialAsset::MaterialAsset(AssetManager *manager) : Asset(manager)
    {
        this->_type = EAssetType::Material;
        this->_originData = json::object();
        this->_layer = ERendererLayer::None;
    }
    MaterialAsset::MaterialAsset(AssetManager *manager, std::string path, std::string name) : Asset(manager, path, name)
    {
        this->_type = EAssetType::Material;
        this->_originData = json::object();
    }
    void MaterialAsset::create(MaterialAsset *mtl)
    {
        if (mtl == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot create material: source material is null");
            return;
        }
        this->create(mtl->getOriginData());
    }
    void MaterialAsset::create(const json &materialData)
    {

        if (!materialData.contains("layer"))
        {
            LOGW("[Boo:MaterialAsset]::Material layer property not found");
            return;
        }
        int layer = materialData["layer"].get<int>();
        if (layer != int(ERendererLayer::UI) && layer != int(ERendererLayer::Model))
        {
            LOGE("[Boo:MaterialAsset]::Invalid material layer: must be UI or 3D");
            return;
        }
        this->_layer = (ERendererLayer)layer;
        this->_gfxMaterial = BooGfx::GfxManager::getInstance()->createMaterial(this->_uuid, BooGfx::GfxRendererLayer(layer)); //, BooGfx::GfxRendererType(type), vert, frag
        this->_parse(materialData);
    }
    void MaterialAsset::sync(MaterialAsset *mtl)
    {
        if (mtl == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot sync material: source material is null");
            return;
        }
        const json &materialData = mtl->getOriginData();
        if (!materialData.contains("layer"))
        {
            LOGW("[Boo:MaterialAsset]::Material layer property not found");
            return;
        }
        int layer = materialData["layer"].get<int>();
        if (layer != int(this->_layer))
        {
            LOGE("[Boo:MaterialAsset]::Invalid material layer: must be same");
            return;
        }
        this->_parse(mtl->getOriginData());
    }

    void MaterialAsset::_parse(const json &materialData)
    {
        this->_originData = materialData;
        this->_parseRendererState();
        this->_parseProperties();
        this->_parseTextures();
    }
    void MaterialAsset::_parseRendererState()
    {
        if (this->_originData.contains("vert"))
        {
            std::string vert = this->_originData["vert"].get<std::string>();
            this->_manager->loadAsset(vert);
            this->_gfxMaterial->setVertexShader(vert);
        }
        if (this->_originData.contains("frag"))
        {
            std::string frag = this->_originData["frag"].get<std::string>();
            this->_manager->loadAsset(frag);
            this->_gfxMaterial->setFragmentShader(frag);
        }
        // 渲染类型:透明/不透明
        if (this->_originData.contains("type"))
        {
            int type = this->_originData["type"].get<int>();
            this->_gfxMaterial->setRenderType((BooGfx::GfxRendererType)type);
        }
        // 多边形模式
        if (this->_originData.contains("polygonMode"))
        {
            BooGfx::GfxRendererStatePolygonMode polygonMode = (BooGfx::GfxRendererStatePolygonMode)this->_originData["polygonMode"].get<int>();
            this->_gfxMaterial->setPolygonMode(polygonMode);
        }
        // 剔除模式
        if (this->_originData.contains("cullMode"))
        {
            BooGfx::GfxRendererStateCullMode cullMode = (BooGfx::GfxRendererStateCullMode)this->_originData["cullMode"].get<int>();
            this->_gfxMaterial->setCullMode(cullMode);
        }
        // 深度测试
        if (this->_originData.contains("depthTest"))
        {
            this->_gfxMaterial->setDepthTest(this->_originData["depthTest"].get<int>());
        }
        // 深度写入
        if (this->_originData.contains("depthWrite"))
        {
            this->_gfxMaterial->setDepthWrite(this->_originData["depthWrite"].get<int>());
        }
        // 深度比较操作
        if (this->_originData.contains("depthCompareOp"))
        {
            BooGfx::GfxRendererStateCompareOp compareOp = (BooGfx::GfxRendererStateCompareOp)this->_originData["depthCompareOp"].get<int>();
            this->_gfxMaterial->setDepthCompareOp(compareOp);
        }
        // 模板测试
        if (this->_originData.contains("stencilTest"))
        {
            this->_gfxMaterial->setStencilTest(this->_originData["stencilTest"].get<int>());
        }
        // 正面三角形（逆时针）的Stencil操作
        if (this->_originData.contains("stencilFrontCompareOp"))
        {
            BooGfx::GfxRendererStateCompareOp compareOp = (BooGfx::GfxRendererStateCompareOp)this->_originData["stencilFrontCompareOp"].get<int>();
            this->_gfxMaterial->setStencilFrontCompareOp(compareOp);
        }
        // 正面三角形（逆时针）的Stencil操作
        if (this->_originData.contains("stencilFrontFailOp"))
        {
            BooGfx::GfxRendererStateStencilOp failOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilFrontFailOp"].get<int>();
            this->_gfxMaterial->setStencilFrontFailOp(failOp);
        }
        // 正面三角形（逆时针）的Stencil操作
        if (this->_originData.contains("stencilFrontDepthFailOp"))
        {
            BooGfx::GfxRendererStateStencilOp depthFailOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilFrontDepthFailOp"].get<int>();
            this->_gfxMaterial->setStencilFrontDepthFailOp(depthFailOp);
        }
        // 正面三角形（逆时针）的Stencil操作
        if (this->_originData.contains("stencilFrontPassOp"))
        {
            BooGfx::GfxRendererStateStencilOp passOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilFrontPassOp"].get<int>();
            this->_gfxMaterial->setStencilFrontPassOp(passOp);
        }
        // // 正面三角形（逆时针）的Stencil操作
        // if(originData.contains("stencilFrontCompareMask")){
        //     this->_rendererState.stencilFrontCompareMask = originData["stencilFrontCompareMask"];
        // }else{
        //     this->_rendererState.stencilFrontCompareMask = 0xFFFFFFFF;
        // }
        // // 正面三角形（逆时针）的Stencil操作
        // if(originData.contains("stencilFrontWriteMask")){
        //     this->_rendererState.stencilFrontWriteMask = originData["stencilFrontWriteMask"];
        // }else{
        //     this->_rendererState.stencilFrontWriteMask = 0xFFFFFFFF;
        // }
        // // 正面三角形（逆时针）的Stencil操作
        // if(originData.contains("stencilFrontRreference")){
        //     this->_rendererState.stencilFrontRreference = originData["stencilFrontRreference"];
        // }else{
        //     this->_rendererState.stencilFrontRreference = 0;
        // }
        // 反面三角形（顺时针）的Stencil操作
        if (this->_originData.contains("stencilBackCompareOp"))
        {
            BooGfx::GfxRendererStateCompareOp compareOp = (BooGfx::GfxRendererStateCompareOp)this->_originData["stencilBackCompareOp"].get<int>();
            this->_gfxMaterial->setStencilBackCompareOp(compareOp);
        }
        // 反面三角形（顺时针）的Stencil操作
        if (this->_originData.contains("stencilBackFailOp"))
        {
            BooGfx::GfxRendererStateStencilOp failOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilBackFailOp"].get<int>();
            this->_gfxMaterial->setStencilBackFailOp(failOp);
        }
        // 反面三角形（顺时针）的Stencil操作
        if (this->_originData.contains("stencilBackDepthFailOp"))
        {
            BooGfx::GfxRendererStateStencilOp depthFailOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilBackDepthFailOp"].get<int>();
            this->_gfxMaterial->setStencilBackDepthFailOp(depthFailOp);
        }
        // 正面三角形（逆时针）的Stencil操作
        if (this->_originData.contains("stencilBackPassOp"))
        {
            BooGfx::GfxRendererStateStencilOp passOp = (BooGfx::GfxRendererStateStencilOp)this->_originData["stencilBackPassOp"].get<int>();
            this->_gfxMaterial->setStencilBackPassOp(passOp);
        }
        // 反面三角形（顺时针）的Stencil操作
        // if(originData.contains("stencilBackCompareMask")){
        //     this->_rendererState.stencilBackCompareMask = originData["stencilBackCompareMask"];
        // }else{
        //     this->_rendererState.stencilBackCompareMask = 0xFFFFFFFF;
        // }
        // // 反面三角形（顺时针）的Stencil操作
        // if(originData.contains("stencilBackWriteMask")){
        //     this->_rendererState.stencilBackWriteMask = originData["stencilBackWriteMask"];
        // }else{
        //     this->_rendererState.stencilBackWriteMask = 0xFFFFFFFF;
        // }
        // // 反面三角形（顺时针）的Stencil操作
        // if(originData.contains("stencilBackRreference")){
        //     this->_rendererState.stencilBackRreference = originData["stencilBackRreference"];
        // }else{
        //     this->_rendererState.stencilBackRreference = 0;
        // }

        // 颜色缓和
        // 开关
        if (this->_originData.contains("colorBlend"))
        {
            this->_gfxMaterial->setColorBlend((int)this->_originData["colorBlend"]);
        }
        // 源颜色混合因子
        if (this->_originData.contains("srcColorBlendFactor"))
        {
            BooGfx::GfxRendererStateColorBlendFactor srcColorBlendFactor = (BooGfx::GfxRendererStateColorBlendFactor)this->_originData["srcColorBlendFactor"].get<int>();
            this->_gfxMaterial->setSrcColorBlendFactor(srcColorBlendFactor);
        }
        // 目标颜色混合因子
        if (this->_originData.contains("dstColorBlendFactor"))
        {
            BooGfx::GfxRendererStateColorBlendFactor dstColorBlendFactor = (BooGfx::GfxRendererStateColorBlendFactor)this->_originData["dstColorBlendFactor"].get<int>();
            this->_gfxMaterial->setDstColorBlendFactor(dstColorBlendFactor);
        }
        // 颜色混合操作
        if (this->_originData.contains("colorBlendOp"))
        {
            BooGfx::GfxRendererStateColorBlendOp colorBlendOp = (BooGfx::GfxRendererStateColorBlendOp)this->_originData["colorBlendOp"].get<int>();
            this->_gfxMaterial->setColorBlendOp(colorBlendOp);
        }
        // 源alpha混合因子
        if (this->_originData.contains("srcAlphaBlendFactor"))
        {
            BooGfx::GfxRendererStateColorBlendFactor srcAlphaBlendFactor = (BooGfx::GfxRendererStateColorBlendFactor)this->_originData["srcAlphaBlendFactor"].get<int>();
            this->_gfxMaterial->setSrcAlphaBlendFactor(srcAlphaBlendFactor);
        }
        // 目标alpha混合因子
        if (this->_originData.contains("dstAlphaBlendFactor"))
        {
            BooGfx::GfxRendererStateColorBlendFactor dstAlphaBlendFactor = (BooGfx::GfxRendererStateColorBlendFactor)this->_originData["dstAlphaBlendFactor"].get<int>();
            this->_gfxMaterial->setDstAlphaBlendFactor(dstAlphaBlendFactor);
        }
        // alpha混合操作
        if (this->_originData.contains("alphaBlendOp"))
        {
            BooGfx::GfxRendererStateColorBlendOp alphaBlendOp = (BooGfx::GfxRendererStateColorBlendOp)this->_originData["alphaBlendOp"].get<int>();
            this->_gfxMaterial->setAlphaBlendOp(alphaBlendOp);
        }
    }
    void MaterialAsset::_parseProperties()
    {
        if (!this->_originData.contains("properties"))
        {
            LOGW("[Boo:MaterialAsset]::Properties not found in material data");
            return;
        }
        this->_properties.clear();
        json &properties = this->_originData["properties"];
        if (properties.is_array())
        {
            for (int i = 0; i < properties.size(); i++)
            {
                json &param = properties[i];
                std::string name = param["name"];
                std::string type = param["type"];
                if (type == "int")
                {
                    int value = param["value"].get<int>();
                    BooGfx::GfxMaterialDataBlock block = {};
                    block.key = name;
                    block.offset = 0;
                    block.size = sizeof(int);
                    block.type = BooGfx::GfxMaterialPropertyType::Int;
                    block.data = new int(value);
                    this->_properties.push_back(block);
                }
                else if (type == "float")
                {
                    float value = param["value"].get<float>();
                    BooGfx::GfxMaterialDataBlock block = {};
                    block.key = name;
                    block.offset = 0;
                    block.size = sizeof(float);
                    block.type = BooGfx::GfxMaterialPropertyType::Float;
                    block.data = new float(value);
                    this->_properties.push_back(block);
                }
                else if (type == "vec2")
                {
                    float x = param["value"][0];
                    float y = param["value"][1];
                    float *value = new float[2]; // ✅ 动态分配数组
                    value[0] = x;
                    value[1] = y;
                    BooGfx::GfxMaterialDataBlock block = {};
                    block.key = name;
                    block.offset = 0;
                    block.size = sizeof(float) * 2;
                    block.type = BooGfx::GfxMaterialPropertyType::Vec2;
                    block.data = value;
                    this->_properties.push_back(block);
                }
                else if (type == "vec3")
                {
                    float x = param["value"][0];
                    float y = param["value"][1];
                    float z = param["value"][2];
                    float *value = new float[3]; // ✅ 动态分配数组
                    value[0] = x;
                    value[1] = y;
                    value[2] = z;
                    BooGfx::GfxMaterialDataBlock block = {};
                    block.key = name;
                    block.offset = 0;
                    block.size = sizeof(float) * 3;
                    block.type = BooGfx::GfxMaterialPropertyType::Vec3;
                    block.data = value;
                    this->_properties.push_back(block);
                }
                else if (type == "vec4")
                {
                    float x = param["value"][0];
                    float y = param["value"][1];
                    float z = param["value"][2];
                    float w = param["value"][3];
                    float *value = new float[4]; // ✅ 动态分配数组
                    value[0] = x;
                    value[1] = y;
                    value[2] = z;
                    value[3] = w;
                    BooGfx::GfxMaterialDataBlock block = {};
                    block.key = name;
                    block.offset = 0;
                    block.size = sizeof(float) * 4;
                    block.type = BooGfx::GfxMaterialPropertyType::Vec4;
                    block.data = value;
                    this->_properties.push_back(block);
                }
                else
                {
                    LOGW("[Boo:MaterialAsset]::Unable to identify data type: %s", type.c_str());
                }
            }
        }
        this->_gfxMaterial->setProperties(this->_properties);
    }
    void MaterialAsset::_parseTextures()
    {
        if (!this->_originData.contains("textures"))
        {
            return;
        }
        json &textures = this->_originData["textures"];
        if (textures.is_array())
        {
            for (int i = 0; i < textures.size(); i++)
            {
                json &texture = textures[i];
                std::string name = texture["name"];
                std::string path = texture["path"];
                if (!name.empty())
                {
                    TextureAsset *asset = nullptr;
                    if (!path.empty())
                    {
                        asset = dynamic_cast<TextureAsset *>(this->_manager->getAsset(path, true));
                    }
                    else
                    {
                        asset = dynamic_cast<TextureAsset *>(this->_manager->getAsset(AssetBuiltinTexture::Alpha, true));
                    }
                    this->_textureNames.push_back(name);
                    this->_textures.push_back(asset);
                    this->_gfxMaterial->setTexture(i, asset == nullptr ? nullptr : asset->getGfxTexture());
                }
            }
        }
    }

    void MaterialAsset::setRenderType(ERendererType renderType)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }
        this->_originData["type"] = (int)renderType;
        this->_gfxMaterial->setRenderType((BooGfx::GfxRendererType)renderType);
    }
    void MaterialAsset::setCullMode(ERendererCullMode cullMode)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }
        this->_originData["cullMode"] = (int)cullMode;
        this->_gfxMaterial->setCullMode((BooGfx::GfxRendererStateCullMode)cullMode);
    }

    void MaterialAsset::setVertexShader(const std::string &vert)
    {
        if (vert.empty())
        {
            LOGE("[Boo:MaterialAsset]::Cannot set vertex shader: path is empty %s", this->_name.c_str());
            return;
        }
        ShaderAsset *vertex = dynamic_cast<ShaderAsset *>(this->_manager->getAsset(vert, true));
        if (vertex == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set vertex shader: asset is null or invalid path");
            return;
        }
        this->setVertexShader(vertex);
    }
    void MaterialAsset::setFragmentShader(const std::string &frag)
    {
        if (frag.empty())
        {
            LOGE("[Boo:MaterialAsset]::Cannot set fragment shader: path is empty");
            return;
        }
        ShaderAsset *fragment = dynamic_cast<ShaderAsset *>(this->_manager->getAsset(frag, true));
        if (fragment == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set fragment shader: asset is null or invalid path");
            return;
        }
        this->setFragmentShader(fragment);
    }
    void MaterialAsset::setVertexShader(ShaderAsset *vertex)
    {
        if (vertex == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set vertex shader: shader asset is null");
            return;
        }
        if (this->_gfxMaterial == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set vertex shader: graphics material is null");
            return;
        }
        // this->_originData["vert"] = vertex->getPath();
        // LOGI("setVertexShader: %s %s", this->_name.c_str(), vertex->getPath().c_str());
        this->_gfxMaterial->setVertexShader(vertex->getPath());
    }
    void MaterialAsset::setFragmentShader(ShaderAsset *fragment)
    {
        if (fragment == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set fragment shader: shader asset is null");
            return;
        }
        if (this->_gfxMaterial == nullptr)
        {
            LOGE("[Boo:MaterialAsset]::Cannot set fragment shader: graphics material is null");
            return;
        }
        // this->_originData["frag"] = fragment->getPath();
        // LOGI("setFragmentShader: %s", fragment->getPath().c_str());
        this->_gfxMaterial->setFragmentShader(fragment->getPath());
    }

    void MaterialAsset::setSkinMatrices(const std::vector<std::array<float, 16>> &matrices)
    {
        this->_gfxMaterial->setSkinMatrices(matrices);
    }

    void MaterialAsset::clearSkinData()
    {
        this->_gfxMaterial->clearSkinData();
    }

    void MaterialAsset::setModelWorldMatrix(const std::array<float, 16> &modelMatrix)
    {
        this->_gfxMaterial->setModelWorldMatrix(modelMatrix);
    }
    /**
     * @brief 设置模型世界矩阵的逆转置矩阵
     * @param modelMatrixIT 模型世界矩阵的逆转置矩阵
     */
    void MaterialAsset::setModelWorldMatrixIT(const std::array<float, 16> &modelMatrixIT)
    {
        this->_gfxMaterial->setModelWorldMatrixIT(modelMatrixIT);
    }
    void MaterialAsset::setUIColor(float r, float g, float b, float w)
    {
        this->_gfxMaterial->setUIColor(r, g, b, w);
    }
    void MaterialAsset::setUIAtlasFrame(float &sourceX, float &sourceY, float &sourceWidth, float &sourceHeight, float &colorX, float &colorY, float &colorWidth, float &colorHeight)
    {
        this->_gfxMaterial->setUIAtlasFrame(sourceX, sourceY, sourceWidth, sourceHeight, colorX, colorY, colorWidth, colorHeight);
    }
    void MaterialAsset::setTexture(const std::string &path)
    {
        TextureAsset *texture = dynamic_cast<TextureAsset *>(this->_manager->getAsset(path, true));
        this->setTexture(texture);
    }
    void MaterialAsset::setTexture(TextureAsset *texture)
    {
        if (this->_textureNames.empty())
        {
            return;
        }
        const std::string &name = this->_textureNames[0];
        this->setTexture(name, texture);
    }
    void MaterialAsset::setTexture(const std::string &name, const std::string &texturePath)
    {
        if (name.empty() || texturePath.empty())
        {
            return;
        }
        std::string path = texturePath;
        TextureAsset *texture = dynamic_cast<TextureAsset *>(this->_manager->getAsset(path, true));
        this->setTexture(name, texture);
    }
    void MaterialAsset::setTexture(const std::string &name, TextureAsset *texture)
    {
        if (name.empty())
        {
            return;
        }
        if (texture == nullptr)
        {

            if (this->_layer == ERendererLayer::UI)
            {
                texture = dynamic_cast<TextureAsset *>(this->_manager->getAsset(AssetBuiltinTexture::Alpha, true));
            }
            else if (this->_layer == ERendererLayer::Model)
            {
                texture = dynamic_cast<TextureAsset *>(this->_manager->getAsset(AssetBuiltinTexture::Default, true));
            }
        }
        for (size_t i = 0; i < this->_textureNames.size(); i++)
        {
            std::string &textureName = this->_textureNames[i];
            if (textureName == name)
            {
                this->_textures[i] = texture;
                this->_gfxMaterial->setTexture(i, texture == nullptr ? nullptr : texture->getGfxTexture());
                break;
            }
        }
    }
    const std::vector<TextureAsset *> &MaterialAsset::getTextures()
    {
        return this->_textures;
    }
    void MaterialAsset::setRenderTexture(BooGfx::GfxRenderTexture *renderTexture)
    {
        if (this->_textures.empty())
        {
            return;
        }
        if (this->_textures.empty() || this->_textureNames.empty())
        {
            return;
        }
        const std::string &name = this->_textureNames[0];
        this->setRenderTexture(name, renderTexture);
    }
    void MaterialAsset::setRenderTexture(const std::string &name, BooGfx::GfxRenderTexture *renderTexture)
    {
        if (name.empty())
        {
            return;
        }
        for (size_t i = 0; i < this->_textureNames.size(); i++)
        {
            std::string &textureName = this->_textureNames[i];
            if (textureName == name)
            {
                this->_gfxMaterial->setTexture(i, renderTexture);
                break;
            }
        }
    }

    void MaterialAsset::setProperty(const std::string &name, const std::string &type, const json &value)
    {
        if (type == "int" && value.is_number_integer())
        {
            this->setProperty(name, value.get<int>());
        }
        else if (type == "float" && value.is_number_float())
        {
            this->setProperty(name, value.get<float>());
        }
        else if (type == "vec2" && value.is_array() && value.size() == 2)
        {
            this->setProperty(name, value[0], value[1]);
        }
        else if (type == "vec3" && value.is_array() && value.size() == 3)
        {
            this->setProperty(name, value[0], value[1], value[2]);
        }
        else if (type == "vec4" && value.is_array() && value.size() == 4)
        {
            this->setProperty(name, value[0], value[1], value[2], value[3]);
        }
    }
    void MaterialAsset::setProperty(const std::string &name, int value)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }
        json &properties = this->_originData["properties"];
        for (auto &prop : properties)
        {
            if (prop["name"] == name && prop["type"] == "int")
            {
                // prop["value"] = value;
                this->_gfxMaterial->setPropertyInt(name, value);
                break;
            }
        }
    }
    void MaterialAsset::setProperty(const std::string &name, float value)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }
        json &properties = this->_originData["properties"];
        for (auto &prop : properties)
        {
            if (prop["name"] == name && prop["type"] == "float")
            {
                // prop["value"] = value;
                this->_gfxMaterial->setPropertyFloat(name, value);
                break;
            }
        }
    }
    void MaterialAsset::setProperty(const std::string &name, float x, float y)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }

        json &properties = this->_originData["properties"];
        for (auto &prop : properties)
        {
            if (prop["name"] == name && prop["type"] == "vec2")
            {
                // prop["value"] = {x, y};
                this->_gfxMaterial->setPropertyVec2(name, x, y);
                break;
            }
        }
    }
    void MaterialAsset::setProperty(const std::string &name, float x, float y, float z)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }

        json &properties = this->_originData["properties"];
        for (auto &prop : properties)
        {
            if (prop["name"] == name && prop["type"] == "vec3")
            {
                // prop["value"] = {x, y, z};
                this->_gfxMaterial->setPropertyVec3(name, x, y, z);
                break;
            }
        }
    }
    void MaterialAsset::setProperty(const std::string &name, float x, float y, float z, float w)
    {
        if (this->_gfxMaterial == nullptr)
        {
            return;
        }

        json &properties = this->_originData["properties"];
        for (auto &prop : properties)
        {
            if (prop["name"] == name && prop["type"] == "vec4")
            {
                // prop["value"] = {x, y, z, w};
                this->_gfxMaterial->setPropertyVec4(name, x, y, z, w);
                break;
            }
        }
    }

    const json &MaterialAsset::getOriginData()
    {
        return this->_originData;
    }
    BooGfx::GfxMaterial *MaterialAsset::getGfxMaterial()
    {
        return this->_gfxMaterial;
    }
    void MaterialAsset::destroy()
    {
        // 销毁渲染材质
        BooGfx::GfxManager::getInstance()->destroyMaterial(this->_gfxMaterial);
        this->_gfxMaterial = nullptr;
        // 销毁着色器 不去销毁,只清空指针
        // 销毁属性 数据
        for (auto &block : this->_properties)
        {
            if (block.data == nullptr)
                continue;
            if (block.type == BooGfx::GfxMaterialPropertyType::Vec2 ||
                block.type == BooGfx::GfxMaterialPropertyType::Vec3)
            {
                delete[] static_cast<float *>(block.data);
            }
            else if (block.type == BooGfx::GfxMaterialPropertyType::Int)
            {
                delete static_cast<int *>(block.data);
            }
            else
            {
                delete static_cast<float *>(block.data);
            }
            block.data = nullptr;
        }
        this->_properties.clear();
    }


    MaterialAsset::~MaterialAsset()
    {

    }

} // namespace Boo