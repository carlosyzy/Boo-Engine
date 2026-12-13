#include "ui-sprite.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"
#include "core/renderer/camera.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/atlas-asset.h"
#include "core/gfx/gfx.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/gfx/base/gfx-material.h"

namespace Boo
{

	UISprite::UISprite(std::string name, Node *node, std::string uuid) : UIRenderer(name, node, uuid)
	{
		this->sizeMode = ESizeMode::Custom;
		// 默认纹理
		this->_textureAsset = nullptr;
		this->_materialAsset = nullptr;
		this->_meshAsset = nullptr;
		this->_resetAtlasFrame();
		// 默认UI材质
		this->_createDefaultMaterial();
		// 默认UI网格
		this->_createDefaultMesh();
	}
	void UISprite::_createDefaultMaterial()
	{
		MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UI));
		this->_materialAsset = assetManager->cloneMaterial(mtl);
		this->_materialAsset->setTexture(AssetBuiltinTexture::Alpha);
	}

	void UISprite::_createDefaultMesh()
	{
		this->_meshAsset = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
	}

	void UISprite::OnAwake()
	{
		UIRenderer::OnAwake();
	}

	void UISprite::OnEnable()
	{
		UIRenderer::OnEnable();
		this->_updateUIViewMatrix();
	}

	void UISprite::setColor(Color &color)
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
	void UISprite::setColor(std::string color)
	{
		if (color == this->_color.hexString())
		{
			return;
		}
		Color c(color);
		this->setColor(c.getR(), c.getG(), c.getB(), c.getA());
	}
	void UISprite::setAlpha(float alpha)
	{
		if (alpha == this->_color.getA())
			return;
		Color c(this->_color);
		c.setA(alpha);
		this->setColor(c.getR(), c.getG(), c.getB(), c.getA());
	}
	void UISprite::setColor(float r, float g, float b, float a)
	{
		if (r == this->_color.getR() &&
			g == this->_color.getG() &&
			b == this->_color.getB() &&
			a == this->_color.getA())
		{
			return;
		}
		this->_color.set(r, g, b, a);
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->setUIColor(this->_color.getR(), this->_color.getG(), this->_color.getB(), this->_color.getA());
		}
	}

	void UISprite::setMaterial(std::string material)
	{
		MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(material, true));
		if (mtl == nullptr)
		{
			LOGE("[Boo:UISprite]::Material not found (path: %s)", material.c_str());
			return;
		}
		this->setMaterial(mtl);
	}
	void UISprite::setMaterial(MaterialAsset *material)
	{
		if (material == nullptr)
		{
			LOGE("[Boo:UISprite]::Cannot set material: material pointer is null");
			return;
		}
		this->_materialAsset->sync(material);
		this->_materialAsset->setTexture(this->_textureAsset);
		this->_materialAsset->setUIColor(this->_color.getR(), this->_color.getG(), this->_color.getB(), this->_color.getA());
		this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
		this->_materialAsset->setModelWorldMatrix(this->_uiViewMatrix.data());
	}
	MaterialAsset *UISprite::getMaterial()
	{
		return this->_materialAsset;
	}

	void UISprite::setTexture(std::string path)
	{
		this->_cleanAsyncLoadCall();
		TextureAsset *texture = dynamic_cast<TextureAsset *>(assetManager->getAsset(path, true));
		this->setTexture(texture);
	}
	void UISprite::setTexture(TextureAsset *texture)
	{
		this->_cleanAsyncLoadCall();
		this->_resetAtlasFrame();
		// 从图集切回散图时恢复完整纹理UV，避免沿用上一帧的裁剪区域。
		this->_atlasAsset = nullptr;
		this->_textureAsset = texture;
		if (this->sizeMode == ESizeMode::Raw)
		{
			float width = this->_textureAsset != nullptr ? this->_textureAsset->getWidth() : 10.0f;
			float height = this->_textureAsset != nullptr ? this->_textureAsset->getHeight() : 10.0f;
			this->_node2D->removeSizeLock(ENode2DSizeLock::SpriteRaw);
			this->_node2D->setSize(width, height);
			this->_node2D->addSizeLock(ENode2DSizeLock::SpriteRaw);
		}
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->setTexture(this->_textureAsset);
			this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
		}
	}
	void UISprite::setTextureAsync(std::string path)
	{
		this->_cleanAsyncLoadCall();
		this->_asyncTextureId = assetManager->asyncLoadAsset(path, [this](Asset *asset)
															 { this->setTexture(dynamic_cast<TextureAsset *>(asset)); });
	}
	void UISprite::setAtlasFrame(std::string path, std::string frameName)
	{
		this->_cleanAsyncLoadCall();
		if (path.empty() || frameName.empty())
		{
			LOGE("[Boo:UISprite]::Cannot set atlas frame: path or frame name is empty");
			return;
		}
		AtlasAsset *atlas = dynamic_cast<AtlasAsset *>(assetManager->getAsset(path, true));
		this->setAtlasFrame(atlas, frameName);
	}
	void UISprite::setAtlasFrame(AtlasAsset *atlas, std::string frameName)
	{
		this->_cleanAsyncLoadCall();
		if (atlas == nullptr || frameName.empty())
		{
			LOGE("[Boo:UISprite]::Cannot set atlas frame: atlas or frame name is null");
			return;
		}
		this->_atlasAsset = atlas;
		this->_textureAsset = atlas->getTextureAsset();
		this->_updateAtlasFrameData(frameName);
		if (this->sizeMode == ESizeMode::Raw)
		{
			this->_node2D->setSize(this->_atlasFrame.sourceWidth, this->_atlasFrame.sourceHeight);
			this->_node2D->addSizeLock(ENode2DSizeLock::SpriteRaw);
		}
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->setTexture(this->_textureAsset);
			this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
		}
	}
	void UISprite::setAtlasFrameAsync(std::string path, std::string frameName)
	{
		this->_cleanAsyncLoadCall();
		if (path.empty() || frameName.empty())
		{
			LOGE("[Boo:UISprite]::Cannot set atlas frame: path or frame name is empty");
			return;
		}
		this->_asyncTextureId = assetManager->asyncLoadAsset(path, [this, frameName](Asset *asset)
															 { this->setAtlasFrame(dynamic_cast<AtlasAsset *>(asset), frameName); });
	}

	void UISprite::setSizeMode(ESizeMode sizeMode)
	{
		if (this->sizeMode == sizeMode)
		{
			return;
		}
		this->sizeMode = sizeMode;
		if (this->sizeMode == ESizeMode::Raw)
		{
			if (this->_textureAsset != nullptr)
			{
				float width = this->_textureAsset->getWidth();
				float height = this->_textureAsset->getHeight();
				this->_node2D->removeSizeLock(ENode2DSizeLock::SpriteRaw);
				this->_node2D->setSize(width, height);
			}
			this->_node2D->addSizeLock(ENode2DSizeLock::SpriteRaw);
		}
		else
		{
			this->_node2D->removeSizeLock(ENode2DSizeLock::SpriteRaw);
		}
	}
	void UISprite::_resetAtlasFrame()
	{
		this->_atlasFrame.sourceWidth = 0.0f;
		this->_atlasFrame.sourceHeight = 0.0f;
		this->_atlasFrame.sourceUVX = 0.0f;
		this->_atlasFrame.sourceUVY = 0.0f;
		this->_atlasFrame.sourceUVWidth = 1.0f;
		this->_atlasFrame.sourceUVHeight = 1.0f;
		this->_atlasFrame.colorUVX = 0.0f;
		this->_atlasFrame.colorUVY = 0.0f;
		this->_atlasFrame.colorUVWidth = 1.0f;
		this->_atlasFrame.colorUVHeight = 1.0f;
		this->_atlasFrame.rotated = false ? 0.0f : 1.0f;
	}
	void UISprite::_updateAtlasFrameData(std::string frameName)
	{
		if (this->_atlasAsset == nullptr)
		{
			return;
		}
		const AtlasFrameData &atlasFrameData = this->_atlasAsset->getAtlasFrame(frameName);
		this->_atlasFrame.sourceWidth = atlasFrameData.sourceWidth;
		this->_atlasFrame.sourceHeight = atlasFrameData.sourceHeight;
		this->_atlasFrame.sourceUVX = atlasFrameData.sourceUVX;
		this->_atlasFrame.sourceUVY = atlasFrameData.sourceUVY;
		this->_atlasFrame.sourceUVWidth = atlasFrameData.sourceUVWidth;
		this->_atlasFrame.sourceUVHeight = atlasFrameData.sourceUVHeight;
		this->_atlasFrame.colorUVX = atlasFrameData.colorUVX;
		this->_atlasFrame.colorUVY = atlasFrameData.colorUVY;
		this->_atlasFrame.colorUVWidth = atlasFrameData.colorUVWidth;
		this->_atlasFrame.colorUVHeight = atlasFrameData.colorUVHeight;
		this->_atlasFrame.rotated = atlasFrameData.isRotated ? 1.0f : 0.0f;
	}

	void UISprite::Update(float deltaTime)
	{
		UIRenderer::Update(deltaTime);
	}
	void UISprite::LateUpdate(float deltaTime)
	{
		UIRenderer::LateUpdate(deltaTime);
	}
	void UISprite::Render(Camera *camera)
	{
		UIRenderer::Render(camera);
		if (this->_node->hasFrameTransformFlag() || screen->hasFrameTransformFlag())
		{
			//  后续添加节点层级alpha测试
			this->_updateUIViewMatrix();
		}
		if (this->_materialAsset == nullptr || this->_meshAsset == nullptr)
		{
			return;
		}
		if (this->_node2D->getSize().getHeight() <= 0 || this->_node2D->getSize().getWidth() <= 0)
		{
			return; // 节点不可见
		}

		BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_materialAsset->getGfxMaterial(), this->_meshAsset->getGfxMesh(0));
		// 增加渲染物体数量
		// profiler->addObjectCount(1);
	}
	void UISprite::_updateUIViewMatrix()
	{
		const Mat4 &matrix = this->_node2D->getUIWorldMatrix();
		Mat4::multiply(matrix, screen->getDesignFitPhysicalMatrix(), this->_uiViewMatrix);
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->setModelWorldMatrix(this->_uiViewMatrix.data());
		}
	}
	void UISprite::OnDisable()
	{
		UIRenderer::OnDisable();
	}
	void UISprite::_cleanAsyncLoadCall()
	{
		assetManager->removeAsyncLoadCall(this->_asyncTextureId);
		this->_asyncTextureId = -1;
	}

	void UISprite::OnDestroy()
	{
		UIRenderer::OnDestroy();
		this->_cleanAsyncLoadCall();
		// 材质每个物品都是独立的.直接销毁
		if (this->_materialAsset != nullptr)
		{
			this->_materialAsset->destroy();
		}
		this->_materialAsset = nullptr;
		// 贴图公用, 不需要销毁
		this->_meshAsset = nullptr;
		// 贴图公用, 不需要销毁
		this->_textureAsset = nullptr;
	}
	UISprite::~UISprite()
	{
	}

} // namespace Boo
