#include "shader-asset.h"
#include "core/asset/asset-manager.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-shader.h"

namespace Boo
{
    ShaderAsset::ShaderAsset(AssetManager *manager): Asset(manager)
    {
        this->_type = EAssetType::Shader;
    }
    ShaderAsset::ShaderAsset(AssetManager *manager, std::string path, std::string name) : Asset(manager, path, name),
                                                                   _glslData("")
    {
        this->_type = EAssetType::Shader;
    }

    void ShaderAsset::create(const EShaderType type, const std::string &glslData, const std::map<std::string, int> &macros)
    {
        // this->_glslData = glslData;
        // this->_gfxShader = BooGfx::GfxManager::getInstance()->createGlslShader(this->_uuid, static_cast<BooGfx::GfxShaderType> (type), this->_glslData);
    }
    void ShaderAsset::create(const std::vector<uint32_t> &data)
    {
        this->_gfxShader = BooGfx::GfxManager::getInstance()->createSpirvShader(this->_uuid, data);
    }

    void ShaderAsset::destroy()
    {
        BooGfx::GfxManager::getInstance()->destroyShader(this->_gfxShader);
        this->_gfxShader = nullptr;
    }

} // namespace Boo
