#include "renderer.h"
#include "core/gfx/gfx.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/gfx/base/gfx-material.h"
#include "core/gfx/renderer/gfx-renderer-camera.h"
#include "core/scene/node.h"
namespace Boo
{
    Renderer::Renderer(std::string name, Node *node, std::string uuid)
        : Component(name, node, uuid)
    {
    }
    void Renderer::OnAwake()
	{
		Component::OnAwake();
	}
	void Renderer::OnEnable()
	{
		Component::OnEnable();
	}
	void Renderer::Update(float deltaTime)
	{
		Component::Update(deltaTime);
	}
	void Renderer::LateUpdate(float deltaTime)
	{
		Component::LateUpdate(deltaTime);
	}
	void Renderer::Render(Camera *camera)
	{
		//渲染组件，在渲染的时候调用的函数
	}

	void Renderer::OnDisable()
	{
		Component::OnDisable();
	}
	void Renderer::OnDestroy()
	{
		Component::OnDestroy();
	}
	Renderer::~Renderer()
	{
	}
} // namespace Boo