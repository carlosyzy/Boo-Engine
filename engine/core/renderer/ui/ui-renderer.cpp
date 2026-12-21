#include "ui-renderer.h"
#include <filesystem>
#include "boo.h"
#include "log.h"
#include "core/gfx/gfx.h"
#include "core/gfx/gfx-manager.h"
#include "core/scene/node.h"
#include "core/scene/node-2d.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/gfx/base/gfx-material.h"

namespace Boo
{

	UIRenderer::UIRenderer(std::string name, Node *node, std::string uuid) : Renderer(name, node, uuid),
																			 _uiViewMatrix(Mat4::identity())
	{
		this->_layer = EComponentLayer::Layer2D;
		this->_node2D = dynamic_cast<Node2D *>(node);
	}
	void UIRenderer::OnAwake()
	{
		Renderer::OnAwake();
	}
	void UIRenderer::OnEnable()
	{
		Renderer::OnEnable();
	}
	void UIRenderer::Update(float deltaTime)
	{
		Renderer::Update(deltaTime);
	}
	void UIRenderer::LateUpdate(float deltaTime)
	{
		Renderer::LateUpdate(deltaTime);
	}
	

	void UIRenderer::Render(Camera *camera)
	{
		
	}
	void UIRenderer::OnDisable()
	{
		Component::OnDisable();
	}
	void UIRenderer::OnDestroy()
	{
		Component::OnDestroy();
	}

	UIRenderer::~UIRenderer()
	{
		this->_node2D = nullptr;
	}

} // namespace Boo