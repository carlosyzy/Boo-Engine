#include "ui-bmfont-text.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"
#include "core/renderer/camera.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/bmfont-asset.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/gfx/base/gfx-material.h"
#include "core/util/fmt-util.h"

namespace Boo
{

	UIBMFontText::UIBMFontText(std::string name, Node *node, std::string uuid) : UIRenderer(name, node, uuid),
																				 _text(L"Boo"),
																				 _fontSize(40),
																				 _lineHeight(40),
																				 _materialAsset(nullptr),
																				 _meshAsset(nullptr),
																				 _bmFont(nullptr),
																				 _bmFontCreateResult({})
	{
		this->_createMaterial();
		this->_createDefaultMesh();
		this->_createBMFont();
	}
	void UIBMFontText::_createMaterial()
	{
		MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UI));
		this->_materialAsset = assetManager->cloneMaterial(mtl);
	}
	// 创建默认网格
	void UIBMFontText::_createDefaultMesh()
	{
		this->_meshAsset = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
	}
	void UIBMFontText::_createBMFont()
	{
		Asset *asset = assetManager->getAsset(AssetBuiltinFont::Font);
		BMFontAsset *bmFont = dynamic_cast<BMFontAsset *>(asset);
		if (bmFont != nullptr)
		{
			this->_bmFont = bmFont;
			this->_text = L"Boo";
		}
	}
	void UIBMFontText::OnAwake()
	{
		UIRenderer::OnAwake();
	}

	void UIBMFontText::OnEnable()
	{
		UIRenderer::OnEnable();
		this->_isFontTxtFrameHasDirty = true;
		this->_updateTextSize();
	}
	void UIBMFontText::setBMFont(std::string path)
	{
		BMFontAsset *bmFont = dynamic_cast<BMFontAsset *>(assetManager->getAsset(path, true));
		if (bmFont == nullptr)
		{
			LOGW("[Boo:UIBMFontText]::BMFont asset not found (path: %s)", path.c_str());
			return;
		}
		this->setBMFont(bmFont);
	}
	void UIBMFontText::setBMFont(BMFontAsset *bmFont)
	{
		if (bmFont == nullptr || this->_bmFont == bmFont)
		{
			return;
		}
		this->_bmFont = bmFont;
		this->_isFontTxtFrameHasDirty = true;
		this->_updateTextSize();
	}
	BMFontAsset *UIBMFontText::getBMFont()
	{
		return this->_bmFont;
	}
	void UIBMFontText::setSize(int fontSize)
	{
		this->_fontSize = fontSize;
		this->_isFontTxtFrameHasDirty = true;
		this->_updateTextSize();
	}
	const int &UIBMFontText::getSize()
	{
		return this->_fontSize;
	}
	void UIBMFontText::setLineHeight(int lineHeight)
	{
		this->_lineHeight = lineHeight;
		this->_isFontTxtFrameHasDirty = true;
		this->_updateTextSize();
	}
	const int &UIBMFontText::getLineHeight()
	{
		return this->_lineHeight;
	}
	void UIBMFontText::setText(const std::string &text)
	{
		std::wstring wstr = FmtUtil::utf8_to_wstring(text);
		this->setText(wstr);
	}
	void UIBMFontText::setText(const std::wstring &text)
	{
		this->setText(text.c_str());
	}
	void UIBMFontText::setText(const wchar_t *text)
	{
		if (this->_text == text)
		{
			return;
		}
		this->_text = text;
		this->_isFontTxtFrameHasDirty = true;
		this->_updateTextSize();
	}
	const std::wstring &UIBMFontText::getText()
	{
		return this->_text;
	}
	void UIBMFontText::_updateTextSize()
	{
		float width;
		float height;
		BMFontManager::getInstance()->getTextSize(this->_text, this->_fontSize, this->_lineHeight, this->_bmFont, width, height);
		this->_node2D->setSize(width, height);
	}

	void UIBMFontText::setColor(Color &color)
	{
		if (color.getR() == this->_color.getR() &&
			color.getG() == this->_color.getG() &&
			color.getB() == this->_color.getB() &&
			color.getA() == this->_color.getA())
		{
			return;
		}
		this->setColor(color.getR(), color.getG(), color.getB(), color.getA());
	}
	void UIBMFontText::setColor(std::string color)
	{
		if (color == this->_color.hexString())
		{
			return;
		}
		Color c(color);
		this->setColor(c.getR(), c.getG(), c.getB(), c.getA());
	}
	void UIBMFontText::setAlpha(float alpha)
	{
		if (alpha == this->_color.getA())
			return;
		Color c(this->_color);
		c.setA(alpha);
		this->setColor(c.getR(), c.getG(), c.getB(), c.getA());
	}
	void UIBMFontText::setColor(float r, float g, float b, float a)
	{
		if (r == this->_color.getR() && g == this->_color.getG() &&
			b == this->_color.getB() && a == this->_color.getA())
		{
			return;
		}
		this->_color = Color(r, g, b, a);
		this->_color.set(r, g, b, a);
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->setUIColor(r, g, b, a);
		}
	}
	void UIBMFontText::setMaterial(std::string material)
	{
		MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(material, true));
		if (mtl == nullptr)
		{
			LOGE("[Boo:UIBMFontText]::Material not found (path: %s)", material.c_str());
			return;
		}
		this->setMaterial(mtl);
	}
	void UIBMFontText::setMaterial(MaterialAsset *material)
	{
		if (material == nullptr)
		{
			LOGE("[Boo:UIBMFontText]::Cannot set material: material pointer is null");
			return;
		}
		this->_materialAsset->sync(material);
		this->_materialAsset->setUIColor(this->_color.getR(), this->_color.getG(), this->_color.getB(), this->_color.getA());
		this->_materialAsset->setTexture(this->_bmFontCreateResult.texture);
	}

	void UIBMFontText::Update(float deltaTime)
	{
		UIRenderer::Update(deltaTime);
	}
	void UIBMFontText::LateUpdate(float deltaTime)
	{
		UIRenderer::LateUpdate(deltaTime);
	}
	void UIBMFontText::Render(Camera *camera)
	{
		UIRenderer::Render(camera);
		if (this->_text.size() <= 0 || this->_fontSize <= 0 || this->_bmFont == nullptr)
		{
			return;
		}
		this->_updateBMFontCharacterDatas();
		if (this->_bmFontCreateResult.characters.empty())
		{
			return;
		}
		if (this->_meshAsset == nullptr || this->_materialAsset == nullptr)
		{
			return;
		}

		for (int i = 0; i < this->_bmFontCreateResult.characters.size(); i++)
		{
			BMFontCharacter &character = this->_bmFontCreateResult.characters[i];
			this->_materialAsset->setModelWorldMatrix(character.uiViewMatrix.data());
			this->_materialAsset->setUIAtlasFrame(character.sourceUVX, character.sourceUVY, character.sourceUVWidth, character.sourceUVHeight, character.sourceUVX, character.sourceUVY, character.sourceUVWidth, character.sourceUVHeight);
			BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_materialAsset->getGfxMaterial(), this->_meshAsset->getGfxMesh(0));
		}
	}
	void UIBMFontText::_updateBMFontCharacterDatas()
	{

		if (this->_isFontTxtFrameHasDirty == true)
		{
			Vec3 charPos;
			Vec3 charScale;
			Quat charRot;
			Mat4 charMatrix;
			const Mat4 &matrix = this->_node2D->getWorldMatrix();
			BMFontManager::getInstance()->create(this, this->_bmFontCreateResult);
			for (int i = 0; i < this->_bmFontCreateResult.characters.size(); i++)
			{
				BMFontCharacter &character = this->_bmFontCreateResult.characters[i];
				charPos.set(character.x, character.y, 0.0f);
				charScale.set(character.width, character.height, 1.0f);
				character.matrix.fromTRS(charPos, charRot, charScale);
				Mat4::multiply(character.matrix, matrix, charMatrix);
				Mat4::multiply(charMatrix, screen->getDesignFitPhysicalMatrix(), character.uiViewMatrix);
			}
			if (this->_materialAsset != nullptr)
			{
				this->_materialAsset->setTexture(this->_bmFontCreateResult.texture);
			}
		}
		else if (this->_node->hasFrameTransformFlag() || screen->hasFrameTransformFlag())
		{
			Mat4 charMatrix;
			const Mat4 &matrix = this->_node2D->getWorldMatrix();
			for (int i = 0; i < this->_bmFontCreateResult.characters.size(); i++)
			{
				BMFontCharacter &character = this->_bmFontCreateResult.characters[i];
				Mat4::multiply(character.matrix, matrix, charMatrix);
				Mat4::multiply(charMatrix, screen->getDesignFitPhysicalMatrix(), character.uiViewMatrix);
			}
		}
		this->_isFontTxtFrameHasDirty = false;
	}
	void UIBMFontText::OnDisable()
	{
		UIRenderer::OnDisable();
	}

	void UIBMFontText::OnDestroy()
	{
		UIRenderer::OnDestroy();
		// 材质是每个渲染组件的独立资源,组件销毁时需要销毁
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->destroy();
			delete this->_materialAsset;
		}
		this->_materialAsset = nullptr;
		// 文字 mesh是全局的,清空不销毁
		this->_meshAsset = nullptr;
		// bmfont 是全局的,不需要销毁
		this->_bmFont = nullptr;
	}
	UIBMFontText::~UIBMFontText()
	{
	}
} // namespace Boo
