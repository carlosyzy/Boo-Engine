#include "asset-builtin.h"
#include "core/asset/asset-cache.h"
#include "core/asset/asset-manager.h"
#include "core/asset/asset.h"
#include "core/asset/bmfont-asset.h"
#include "core/asset/builtin/asset-builtin-bmfont-font.h"
#include "core/asset/builtin/asset-builtin-bmfont-texture.h"
#include "core/asset/builtin/asset-builtin-material-ui-mask.h"
#include "core/asset/builtin/asset-builtin-material-ui-trail.h"
#include "core/asset/builtin/asset-builtin-material-ui.h"
#include "core/asset/builtin/asset-builtin-shader-ui-frag.h"
#include "core/asset/builtin/asset-builtin-shader-ui-mask-frag.h"
#include "core/asset/builtin/asset-builtin-shader-ui-mask-vert.h"
#include "core/asset/builtin/asset-builtin-shader-ui-trail-frag.h"
#include "core/asset/builtin/asset-builtin-shader-ui-trail-vert.h"
#include "core/asset/builtin/asset-builtin-shader-ui-vert.h"
#include "core/asset/builtin/asset-builtin-texture-alpha.h"
#include "core/asset/builtin/asset-builtin-texture-default.h"
#include "core/asset/builtin/asset-builtin-texture-particle.h"
#include "core/asset/builtin/asset-builtin-texture-splash.h"
#include "core/asset/material-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/shader-asset.h"
#include "core/asset/texture-asset.h"
#include "log.h"

namespace Boo {

	AssetBuiltin::AssetBuiltin(AssetManager* manager) : _manager(manager) {
		// 默认图片纹理
		this->_initDefaultTexture();
		// 默认ui网格
		this->_initDefaultMeshUI();
		// 默认ui着色器
		this->_initDefaultUIShader();
		this->_initDefaultUIMaterial();
		// 默认ui 遮罩着色器
		this->_initDefaultUIMaskShader();
		this->_initDefaultUIMaskMaterial();
		// 默认ui拖尾着色器
		this->_initDefaultUITrailShader();
		this->_initDefaultUITrailMaterial();
		this->_initDefaultBmFont();
	}
	void AssetBuiltin::_initDefaultTexture() {
		TextureAsset* _alpha = new TextureAsset(this->_manager, AssetBuiltinTexture::Alpha, AssetBuiltinTexture::Alpha);
		_alpha->create(AssetBuiltinTexture::TextureAlpha_DATA, AssetBuiltinTexture::TextureAlpha_SIZE,ETextureFormat::R8G8B8A8_SRGB);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinTexture::Alpha, _alpha);

		TextureAsset* _default =new TextureAsset(this->_manager, AssetBuiltinTexture::Default,AssetBuiltinTexture::Default);
		_default->create(AssetBuiltinTexture::TextureDefault_DATA,AssetBuiltinTexture::TextureDefault_SIZE,ETextureFormat::R8G8B8A8_SRGB);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinTexture::Default, _default);

		// 默认splash纹理
		TextureAsset* _splash = new TextureAsset(this->_manager, AssetBuiltinTexture::Splash, AssetBuiltinTexture::Splash);
		_splash->create(AssetBuiltinTexture::TextureSplash_DATA,AssetBuiltinTexture::TextureSplash_SIZE,ETextureFormat::R8G8B8A8_SRGB);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinTexture::Splash, _splash);

		// 默认粒子纹理
		TextureAsset* _particle =new TextureAsset(this->_manager, AssetBuiltinTexture::Particle,AssetBuiltinTexture::Particle);
		_particle->create(AssetBuiltinTexture::TextureParticle_DATA,AssetBuiltinTexture::TextureParticle_SIZE,ETextureFormat::R8G8B8A8_SRGB);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinTexture::Particle,_particle);
	}
	void AssetBuiltin::_initDefaultMeshUI() {
		MeshAsset* meshUI =
			new MeshAsset(this->_manager, AssetBuiltinMesh::UI, AssetBuiltinMesh::UI);
		FMeshPrimitive primitive;
		primitive.index = 0;
		primitive.mode = EMeshMode::UI;
		primitive._positions = { -0.5f, 0.5f,  0.0f, -0.5f, -0.5f, 0.0f,
								0.5f,  -0.5f, 0.0f, 0.5f,  0.5f,  0.0f };
		primitive._uvs = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f };
		primitive._indices = { 0, 1, 2, 0, 2, 3 };
		meshUI->create({ primitive });
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinMesh::UI, meshUI);
	}
	void AssetBuiltin::_initDefaultUIShader() {
		ShaderAsset* vert = new ShaderAsset(
			this->_manager, AssetBuiltinShader::UIVert, AssetBuiltinShader::UIVert);
		std::vector<uint32_t> vertSPV(
			std::begin(AssetBuiltinShader::ShaderUIVert_DATA),
			std::end(AssetBuiltinShader::ShaderUIVert_DATA));
		vert->create(vertSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UIVert, vert);
		ShaderAsset* frag = new ShaderAsset(
			this->_manager, AssetBuiltinShader::UIFrag, AssetBuiltinShader::UIFrag);
		std::vector<uint32_t> fragSPV(
			std::begin(AssetBuiltinShader::ShaderUIFrag_DATA),
			std::end(AssetBuiltinShader::ShaderUIFrag_DATA));
		frag->create(fragSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UIFrag, frag);
	}
	void AssetBuiltin::_initDefaultUIMaterial() {
		MaterialAsset* materialUI = new MaterialAsset(
			this->_manager, AssetBuiltinMaterial::UI, AssetBuiltinMaterial::UI);
		json uiMaterial = json::parse(AssetBuiltinMaterial::MaterialUIConstant);
		materialUI->create(uiMaterial);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UI,
			materialUI);
	}

	void AssetBuiltin::_initDefaultBmFont() {
		// 默认字体图集纹理
		TextureAsset* fontAtlas = new TextureAsset(
			this->_manager, AssetBuiltinFont::FontAtlas, AssetBuiltinFont::FontAtlas);
		fontAtlas->create(AssetBuiltinTexture::BmFontTexture_DATA,
			sizeof(AssetBuiltinTexture::BmFontTexture_DATA),ETextureFormat::R8G8B8A8_SRGB);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinFont::FontAtlas,
			fontAtlas);
		// 默认字体文件
		BMFontAsset* bmFont = new BMFontAsset(this->_manager, AssetBuiltinFont::Font,
			AssetBuiltinFont::Font);
		bmFont->create(AssetBuiltinBmFont::BmFontConstant);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinFont::Font, bmFont);
	}
	void AssetBuiltin::_initDefaultUIMaskShader() {
		ShaderAsset* vert =
			new ShaderAsset(this->_manager, AssetBuiltinShader::UIMaskVert,
				AssetBuiltinShader::UIMaskVert);
		std::vector<uint32_t> vertSPV(
			std::begin(AssetBuiltinShader::ShaderUIMaskVert_DATA),
			std::end(AssetBuiltinShader::ShaderUIMaskVert_DATA));
		vert->create(vertSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UIMaskVert,
			vert);

		ShaderAsset* frag =
			new ShaderAsset(this->_manager, AssetBuiltinShader::UIMaskFrag,
				AssetBuiltinShader::UIMaskFrag);
		std::vector<uint32_t> fragSPV(
			std::begin(AssetBuiltinShader::ShaderUIMaskFrag_DATA),
			std::end(AssetBuiltinShader::ShaderUIMaskFrag_DATA));
		frag->create(fragSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UIMaskFrag,
			frag);
	}
	void AssetBuiltin::_initDefaultUIMaskMaterial() {
		// 默认UI遮罩-add材质
		MaterialAsset* materialUIMaskAdd =
			new MaterialAsset(this->_manager, AssetBuiltinMaterial::UIMaskAdd,
				AssetBuiltinMaterial::UIMaskAdd);
		json uiMaskAddMaterial =
			json::parse(AssetBuiltinMaterial::MaterialUIMaskAddConstant);
		materialUIMaskAdd->create(uiMaskAddMaterial);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UIMaskAdd,
			materialUIMaskAdd);
		// 默认UI遮罩-sub材质
		MaterialAsset* materialUIMaskSub =
			new MaterialAsset(this->_manager, AssetBuiltinMaterial::UIMaskSub,
				AssetBuiltinMaterial::UIMaskSub);
		json uiMaskSubMaterial =
			json::parse(AssetBuiltinMaterial::MaterialUIMaskSubConstant);
		materialUIMaskSub->create(uiMaskSubMaterial);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UIMaskSub,
			materialUIMaskSub);
	}
	void AssetBuiltin::_initDefaultUITrailShader() {
		ShaderAsset* vert =
			new ShaderAsset(this->_manager, AssetBuiltinShader::UITrailVert,
				AssetBuiltinShader::UITrailVert);
		std::vector<uint32_t> vertSPV(
			std::begin(AssetBuiltinShader::ShaderUITrailVert_DATA),
			std::end(AssetBuiltinShader::ShaderUITrailVert_DATA));
		vert->create(vertSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UITrailVert,
			vert);

		ShaderAsset* frag =
			new ShaderAsset(this->_manager, AssetBuiltinShader::UITrailFrag,
				AssetBuiltinShader::UITrailFrag);
		std::vector<uint32_t> fragSPV(
			std::begin(AssetBuiltinShader::ShaderUITrailFrag_DATA),
			std::end(AssetBuiltinShader::ShaderUITrailFrag_DATA));
		frag->create(fragSPV);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinShader::UITrailFrag,
			frag);
	}
	void AssetBuiltin::_initDefaultUITrailMaterial() {
		MaterialAsset* materialUITrail =
			new MaterialAsset(this->_manager, AssetBuiltinMaterial::UITrail,
				AssetBuiltinMaterial::UITrail);
		json uiMaterial = json::parse(AssetBuiltinMaterial::MaterialUITrailConstant);
		materialUITrail->create(uiMaterial);
		this->_manager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UITrail,
			materialUITrail);
	}

	// void AssetBuiltin::_initDefaultShaderUIMask()
	// {
	//     ShaderAsset *vert = new ShaderAsset(AssetBuiltinShader::UIMaskVert,
	//     AssetBuiltinShader::UIMaskVert); std::vector<uint32_t>
	//     vertSPV(std::begin(AssetBuiltinShaderUIMaskVert),
	//     std::end(AssetBuiltinShaderUIMaskVert)); vert->create(vertSPV);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinShader::UIMaskVert,
	//     vert); ShaderAsset *frag = new
	//     ShaderAsset(AssetBuiltinShader::UIMaskFrag,
	//     AssetBuiltinShader::UIMaskFrag); std::vector<uint32_t>
	//     fragSPV(std::begin(AssetBuiltinShaderUIMaskFrag),
	//     std::end(AssetBuiltinShaderUIMaskFrag)); frag->create(fragSPV);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinShader::UIMaskFrag,
	//     frag);
	// }

	// void AssetBuiltin::_initDefaultShaderUnlit()
	// {
	//     ShaderAsset *vert = new ShaderAsset(AssetBuiltinShader::UnlitVert,
	//     AssetBuiltinShader::UnlitVert); std::vector<uint32_t>
	//     vertSPV(std::begin(AssetBuiltinShaderUnlitVert),
	//     std::end(AssetBuiltinShaderUnlitVert)); vert->create(vertSPV);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinShader::UnlitVert,
	//     vert); ShaderAsset *frag = new ShaderAsset(AssetBuiltinShader::UnlitFrag,
	//     AssetBuiltinShader::UnlitFrag); std::vector<uint32_t>
	//     fragSPV(std::begin(AssetBuiltinShaderUnlitFrag),
	//     std::end(AssetBuiltinShaderUnlitFrag)); frag->create(fragSPV);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinShader::UnlitFrag,
	//     frag);
	// }

	// void AssetBuiltin::_initDefaultMaterialUIMask()
	// {
	//     // 默认UI遮罩-add材质
	//     MaterialAsset *materialUIMaskAdd = new
	//     MaterialAsset(AssetBuiltinMaterial::UIMaskAdd,
	//     AssetBuiltinMaterial::UIMaskAdd); json uimaskAddMaterialAdd =
	//     json::parse(AssetBuiltinMaterialUIMaskAdd);
	//     materialUIMaskAdd->create(uimaskAddMaterialAdd);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UIMaskAdd,
	//     materialUIMaskAdd);
	//     // 默认UI遮罩-sub材质
	//     MaterialAsset *materialUIMaskSub = new
	//     MaterialAsset(AssetBuiltinMaterial::UIMaskSub,
	//     AssetBuiltinMaterial::UIMaskSub); json uimaskSubMaterialSub =
	//     json::parse(AssetBuiltinMaterialUIMaskSub);
	//     materialUIMaskSub->create(uimaskSubMaterialSub);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinMaterial::UIMaskSub,
	//     materialUIMaskSub);
	// }
	// void AssetBuiltin::_initDefaultMaterialUnlit()
	// {
	//     MaterialAsset *materialUnlit = new
	//     MaterialAsset(AssetBuiltinMaterial::Unlit, AssetBuiltinMaterial::Unlit);
	//     json unlitMaterial = json::parse(AssetBuiltinMaterialUnlit);
	//     materialUnlit->create(unlitMaterial);
	//     assetManager->getAssetsCache()->addAsset(AssetBuiltinMaterial::Unlit,
	//     materialUnlit);
	// }

	AssetBuiltin::~AssetBuiltin() {
	}

} // namespace Boo