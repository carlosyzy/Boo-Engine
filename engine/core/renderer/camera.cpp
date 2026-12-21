#include "camera.h"
#include "boo.h"
#include "log.h"
#include "core/asset/material-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/renderer/renderer-mgr.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-render-texture.h"
#include "core/gfx/renderer/gfx-renderer-camera.h"

namespace Boo
{

	Camera::Camera(std::string name, Node *node, std::string uuid) : Component(name, node, uuid),
																	 _priority(0),
																	 _groupIds(0),
																	 _projection(ECameraProjection::Perspective),
																	 _fov(60.0f),
																	 _nearClip(0.1f),
																	 _farClip(2000.0f),
																	 _orthoHeight(1.0f),
																	 _rendererCamera(nullptr),
																	 _renderTexture(nullptr)

	{
		this->_matView = Mat4::identity();
		this->_matProj = Mat4::identity();
		this->_layer = EComponentLayer::Default;
		this->_width = screen->getPhysicalWidth();
		this->_height = screen->getPhysicalHeight();
		// 创建ui矩阵
		this->_uiMat = Mat4::identity();
		Vec3 position{0.0f, 0.0f, 0.0f};
		Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
		Vec3 scale{float(this->_width), float(this->_height), 1.0f};
		this->_uiMat.fromTRS(position, rotation, scale);
		// 创建rt离屏纹理上屏材质
		MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UI));
		this->_material = assetManager->cloneMaterial(mtl);
		this->_material->setModelWorldMatrix(this->_uiMat.data());
		// 创建rt离屏渲染网格
		this->_mesh = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
		// 创建RT离屏渲染纹理
		this->_rendererCamera = BooGfx::GfxManager::getInstance()->createRendererCameraRT(this->_uuid, "rt", this->_width, this->_height);
		this->_renderTexture = this->_rendererCamera ? this->_rendererCamera->getRenderRT() : nullptr;
		if (this->_material && this->_renderTexture)
		{
			this->_material->setRenderTexture(this->_renderTexture);
		}
	}
	void Camera::OnAwake()
	{
		Component::OnAwake();
	}

	void Camera::OnEnable()
	{
		Component::OnEnable();
		this->_updateProjectionMatrix();
		RendererMgr::getInstance()->mountCamera(this);
	}
	BooGfx::GfxRendererCamera *Camera::getRendererCamera()
	{
		return this->_rendererCamera;
	}
	void Camera::resize(const int width, const int height)
	{
		if (this->_width == width && this->_height == height)
		{
			return;
		}
		this->_width = width;
		this->_height = height;
		// 更新ui矩阵
		Vec3 position{0.0f, 0.0f, 0.0f};
		Quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
		Vec3 scale{float(this->_width), float(this->_height), 1.0f};
		this->_uiMat.fromTRS(position, rotation, scale);
		this->_material->setModelWorldMatrix(this->_uiMat.data());
		// 更新投影矩阵
		this->_updateProjectionMatrix();
		// 更新rt离屏渲染纹理大小
		if (this->_rendererCamera != nullptr)
		{
			this->_rendererCamera->resize(width, height);
		}
	}
	void Camera::setPriority(int priority)
	{
		this->_priority = priority;
		BooGfx::GfxManager::getInstance()->updateRendererCameraPriority(this->_uuid, this->_priority);
	}
	int Camera::getPriority()
	{
		return this->_priority;
	}
	void Camera::setGroupIDs(int groupIds)
	{
		this->_groupIds = groupIds;
	}
	void Camera::addGroupID(int groupId)
	{
		this->_groupIds |= groupId;
	}
	int Camera::getGroupIDs()
	{
		return this->_groupIds;
	}
	void Camera::addGroupID(ENodeGroup groupId)
	{
		this->_groupIds |= (int)groupId;
	}

	void Camera::setProjection(ECameraProjection projection)
	{
		this->_projection = projection;
		this->_updateProjectionMatrix();
	}
	void Camera::Update(float deltaTime)
	{
		Component::Update(deltaTime);
	}
	void Camera::LateUpdate(float deltaTime)
	{
		Component::LateUpdate(deltaTime);
		if (this->_node->hasFrameTransformFlag())
		{
			this->_updateViewMatrix();
		}
	}
	void Camera::RenderBefore()
	{
		if (this->_rendererCamera == nullptr)
		{
			return;
		}
		// 更新当前离屏渲染相机属性
		const Vec3 &position = this->_node->getWorldPosition();
		std::array<float, 4> cameraPosition = {position.getX(), position.getY(), position.getZ(), 0.0f};
		BooGfx::GfxManager::getInstance()->updateRendererCamera(this->_rendererCamera, this->_matView.data(), this->_matProj.data(), cameraPosition);
	}
	void Camera::RenderPresent(BooGfx::GfxRendererCamera *target)
	{
		if (!this->_material || !this->_mesh || !target){
			return;
		}
		BooGfx::GfxManager::getInstance()->submitRendererCameraObject(target, this->_material->getGfxMaterial(), this->_mesh->getGfxMesh(0));
	}
	void Camera::_updateViewMatrix()
	{
		// 1. 获取节点世界矩阵的逆作为初始视图矩阵
		const Mat4 &worldMat = this->_node->getWorldMatrix();
		Mat4::inverse(worldMat, this->_matView);
		// 2. 从逆矩阵中提取 forward 向量（第2列的负值）
		// 列主序: m[col*4+row]
		// m02 = 第0列第2行, m06 = 第1列第2行, m10 = 第2列第2行
		Vec3 forward;
		forward.setX(-this->_matView.getM2());
		forward.setY(-this->_matView.getM6());
		forward.setZ(-this->_matView.getM10());

		// 3. 移除缩放: matView = matView × ScaleMatrix
		const Vec3 &worldScale = this->_node->getWorldScale();
		Mat4 scaleMat;
		scaleMat.scale(worldScale);
		Mat4 tempMat;
		Mat4::multiply(this->_matView, scaleMat, tempMat);
		this->_matView = tempMat;
	}
	void Camera::_updateProjectionMatrix()
	{
		Mat4 worldMat = this->_node->getWorldMatrix();
		if (this->_projection == ECameraProjection::Ortho)
		{
			float left = -(float)this->_width / 2.0f;
			float right = (float)this->_width / 2.0f;
			float top = (float)this->_height / 2.0f;
			float bottom = -(float)this->_height / 2.0f;
			this->_nearClip = -1000.0f;
			this->_farClip = 1000.0f;
			Mat4::ortho(this->_matProj, left, right, bottom, top, this->_nearClip, this->_farClip, -1.0f, 0);
		}
		else if (this->_projection == ECameraProjection::Perspective)
		{
			float fovRad = this->_fov * 3.14159f / 180.0f;
			float aspectRatio = (float)this->_width / (float)this->_height;
			Mat4::perspective(this->_matProj, fovRad, aspectRatio, this->_nearClip, this->_farClip, -1.0f, 0);
		}
	}
	void Camera::OnDisable()
	{
		Component::OnDisable();
		RendererMgr::getInstance()->unmountCamera(this);
	}
	void Camera::OnDestroy()
	{
		Component::OnDestroy();
		BooGfx::GfxManager::getInstance()->destroyRendererCamera(this->_uuid);
		this->_rendererCamera = nullptr;
		this->_renderTexture = nullptr;
	}
	Camera::~Camera()
	{
	}

} // namespace Boo
