#include "gfx-renderer-camera.h"
#include "log.h"
#include "../gfx-device.h"
#include "../base/gfx-mesh.h"
#include "../base/gfx-material.h"
#include "../base/gfx-pipeline.h"
#include "../base/gfx-render-pass.h"
#include "../base/gfx-render-texture.h"
#include "./gfx-renderer-context.h"

#include "./gfx-renderer.h"
#include "./gfx-renderer-camera.h"
#include "./gfx-renderer-instance.h"

namespace BooGfx
{
	/**
	 * @brief 构造函数
	 * 创建上屏渲染相机
	 */
	GfxRendererCamera::GfxRendererCamera(std::string cameraId, GfxDevice *device, GfxRenderer *renderer, GfxRenderPass *pass) : _cameraId(cameraId), _device(device), _renderer(renderer), _pass(pass), _viewport({}), _scissor({}), _renderTexture(nullptr)
	{
		this->_renderTexture = nullptr;
		this->_framebuffers.clear();
		this->_commandBuffers.clear();

		this->_createFramebuffers();
		this->_createCommandBuffers();
		this->_resetPresentViewportScissor();
	}
	/**
	 * @brief 构造函数
	 * 创建离屏渲染相机
	 */
	GfxRendererCamera::GfxRendererCamera(std::string cameraId, GfxDevice *device, GfxRenderer *renderer, GfxRenderPass *pass, int width, int height) : _cameraId(cameraId), _device(device), _renderer(renderer), _pass(pass), _viewport({}), _scissor({}), _renderTexture(nullptr)
	{
		this->_renderTexture = nullptr;
		this->_framebuffers.clear();
		this->_commandBuffers.clear();

		this->_createRenderTexture(width, height);
		this->_resetOffScreenViewportScissor();
	}

	void GfxRendererCamera::init()
	{
	}
	int GfxRendererCamera::getPriority() const
	{
		return this->_priority;
	}
	void GfxRendererCamera::setPriority(int priority)
	{
		this->_priority = priority;
	}
	void GfxRendererCamera::resize(int width, int height)
	{
		if (this->_renderTexture)
		{
			this->_renderTexture->resize(width, height);
		}
		this->_resetOffScreenViewportScissor();
		this->_resetPresentViewportScissor();
	}
	void GfxRendererCamera::cleanSwapChain()
	{
		LOGI("[BooGfx:GfxRendererCamera]::cleanSwapChain");
        this->_cleanRendererBatches();
		this->_cleanFramebuffers();
		this->_cleanCommandBuffers();
		this->_cleanRenderTexture();
	}
	/**
	 * @brief 交换链发生了重置，需要重置相机相关的资源
	 */
	void GfxRendererCamera::resetSwapChain()
	{
		LOGI("[BooGfx:GfxRendererCamera]::resetSwapChain");
        this->_cleanRendererBatches();
		this->_resetRenderTexture();
		this->_createFramebuffers();
		this->_createCommandBuffers();
		this->_resetPresentViewportScissor();
		this->_resetOffScreenViewportScissor();
	}
    void GfxRendererCamera::_cleanRendererBatches()
    {
       for (size_t i = 0; i < this->_uiBatches.size(); i++)
		{
			GfxRendererInstance *batch = this->_uiBatches[i];
			this->_destroyCacheInstances.push_back(batch);
		}
		this->_uiBatches.clear();
        for(auto it : this->_3dOpaqueBatches)
        {
            this->_destroyCacheInstances.push_back(it.second);
        }
        this->_3dOpaqueBatches.clear();
        for(auto it : this->_3dTransparentBatches)
        {
            this->_destroyCacheInstances.push_back(it.second);
        }
        this->_3dTransparentBatches.clear();
    }
	/**
	 * @brief 重置呈现视口和裁剪矩形
	 */
	void GfxRendererCamera::_resetPresentViewportScissor()
	{
		if (this->_renderTexture != nullptr)
		{
			return;
		}
		VkExtent2D swapChainExtent = this->_device->getSwapChainExtent();
		this->_viewport.x = (float)0.0f;
		this->_viewport.y = (float)0.0f;
		this->_viewport.width = (float)swapChainExtent.width;
		this->_viewport.height = (float)swapChainExtent.height;
		this->_viewport.minDepth = 0.0f;
		this->_viewport.maxDepth = 1.0f;
		this->_scissor.offset.x = (int32_t)0;
		this->_scissor.offset.y = (int32_t)0;
		this->_scissor.extent.width = (uint32_t)swapChainExtent.width;
		this->_scissor.extent.height = (uint32_t)swapChainExtent.height;
	}
	void GfxRendererCamera::_resetOffScreenViewportScissor()
	{
		if (this->_renderTexture == nullptr)
		{
			return;
		}
		uint32_t width = this->_renderTexture->getWidth();
		uint32_t height = this->_renderTexture->getHeight();
		this->_viewport.x = 0.0f;
		this->_viewport.y = 0.0f;
		this->_viewport.width = (float)width;
		this->_viewport.height = (float)height;
		this->_viewport.minDepth = 0.0f;
		this->_viewport.maxDepth = 1.0f;
		this->_scissor.offset.x = 0;
		this->_scissor.offset.y = 0;
		this->_scissor.extent.width = width;
		this->_scissor.extent.height = height;
	}
	/**
	 * @brief 创建渲染目标
	 */
	void GfxRendererCamera::_createRenderTexture(int width, int height)
	{
		std::string uuid = this->_cameraId + "_rt";
		this->_renderTexture = new GfxRenderTexture(uuid, this->_device, this->_renderer);
		this->_renderTexture->create(this->_pass, width, height);
	}
	GfxRenderTexture *GfxRendererCamera::getRenderRT()
	{
		return this->_renderTexture;
	}
	void GfxRendererCamera::_cleanRenderTexture()
	{
		if (this->_renderTexture == nullptr)
		{
			return;
		}
		this->_renderTexture->clean();
	}
	void GfxRendererCamera::_resetRenderTexture()
	{
		if (this->_renderTexture == nullptr)
		{
			return;
		}
		this->_renderTexture->reset();
	}

	void GfxRendererCamera::_createFramebuffers()
	{
		if (this->_renderTexture != nullptr)
		{
			return;
		}
		if (this->_pass == nullptr)
		{
			return;
		}
		// 获取交换链图像视图
		std::vector<VkImageView> &swapChainImageViews = this->_device->getSwapChainImageViews();
		if (swapChainImageViews.empty())
		{
			return;
		}
		this->_framebuffers.resize(swapChainImageViews.size());
		// 获取交换链尺寸
		VkExtent2D extent = this->_device->getSwapChainExtent();
		if (extent.width == 0 || extent.height == 0)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Invalid swap chain extent!");
			this->_framebuffers.clear();
			return;
		}
		// 获取 render pass
		VkRenderPass renderPass = this->_pass->getVKRenderPass();
		if (renderPass == VK_NULL_HANDLE)
		{
			this->_framebuffers.clear();
			return;
		}
		for (size_t i = 0; i < swapChainImageViews.size(); i++)
		{
			if (swapChainImageViews[i] == VK_NULL_HANDLE)
			{
				LOGE("[BooGfx:GfxRendererCamera]::Invalid image view at index: %zu", i);
				this->_framebuffers.clear();
				return;
			}
			VkImageView attachments[] = {swapChainImageViews[i]};
			VkFramebufferCreateInfo framebufferInfo = {};
			framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			framebufferInfo.pNext = nullptr;
			framebufferInfo.flags = 0;
			framebufferInfo.renderPass = renderPass;
			framebufferInfo.attachmentCount = 1;
			framebufferInfo.pAttachments = attachments;
			framebufferInfo.width = extent.width;
			framebufferInfo.height = extent.height;
			framebufferInfo.layers = 1;
			// 使用局部变量存储结果，避免在 vkCreateFramebuffer 内部崩溃影响调试
			VkFramebuffer framebuffer = VK_NULL_HANDLE;
			// 尝试使用函数指针直接调用
			VkResult result = this->_device->vkCreateFramebuffer(&framebufferInfo, nullptr, &framebuffer);
			if (result != VK_SUCCESS)
			{
				// 清理已创建的 framebuffers
				for (size_t j = 0; j < i; j++)
				{
					if (this->_framebuffers[j] != VK_NULL_HANDLE)
					{
						this->_device->vkDestroyFramebuffer(this->_framebuffers[j], nullptr);
					}
				}
				this->_framebuffers.clear();
				return;
			}
			this->_framebuffers[i] = framebuffer;
		}
	}
	void GfxRendererCamera::_createCommandBuffers()
	{
		if (this->_renderTexture != nullptr)
		{
			return;
		}
		if (this->_framebuffers.empty())
		{
			return;
		}
		this->_commandBuffers.resize(this->_framebuffers.size());
		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = this->_device->getCommandPool();
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = (uint32_t)this->_commandBuffers.size();
		VkResult result = this->_device->vkAllocateCommandBuffers(&allocInfo, this->_commandBuffers.data());
		if (result != VK_SUCCESS)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Failed to allocate command buffers");
			this->_commandBuffers.clear();
			return;
		}
	}
	void GfxRendererCamera::_cleanFramebuffers()
	{
		for (auto framebuffer : this->_framebuffers)
		{
			this->_device->vkDestroyFramebuffer(framebuffer, nullptr);
		}
		this->_framebuffers.clear();
	}
	void GfxRendererCamera::_cleanCommandBuffers()
	{
		if (!this->_commandBuffers.empty())
		{
			this->_device->vkFreeCommandBuffers(this->_device->getCommandPool(), static_cast<uint32_t>(this->_commandBuffers.size()), this->_commandBuffers.data());
		}
		this->_commandBuffers.clear();
	}

	void GfxRendererCamera::updateRendererTarget(const std::array<float, 16> &viewMatrix,
												 const std::array<float, 16> &projMatrix,
												 std::array<float, 4> &cameraPos)
	{
		this->_viewMatrix = viewMatrix;
		this->_projMatrix = projMatrix;
		this->_cameraPos = cameraPos;
	}
	void GfxRendererCamera::submitRendererTargetObject(GfxMaterial *material, GfxMesh *mesh)
	{
		// std::cout << "GfxRendererCamera::submitRendererTargetObject() material: " << material->getUuid() << std::endl;
		if (this->_pass == nullptr)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Render pass is null when submitting object");
			return;
		}
		if (material == nullptr || mesh == nullptr)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Material or mesh is null when submitting object");
			return;
		}
		if (!mesh->isVisible())
		{

			return;
		}

		const GfxRendererState &pipelineState = material->getRendererState();
		if (pipelineState.layer == GfxRendererLayer::_UI)
		{
			this->_submitRendererTargetObjectUI(material, mesh);
		}
		else if (pipelineState.layer == GfxRendererLayer::_3D)
		{
			this->_submitRendererTargetObjectModel(material, mesh);
		}
	}
	void GfxRendererCamera::_submitRendererTargetObjectUI(GfxMaterial *material, GfxMesh *mesh)
	{
		if (this->_uiBatches.size() <= 0)
		{

			const GfxRendererState &pipelineState = material->getRendererState();
			GfxPipeline *pipeline = this->_renderer->getPipeline(pipelineState, this->_pass->getName());
			// // 创建新的ui批次
			GfxRendererInstance *uiBatch = new GfxRendererInstance(this->_device, this->_renderer);
			uiBatch->init(pipeline, material, mesh);
			uiBatch->setCameraPos(this->_cameraPos);
			uiBatch->setViewMatrix(this->_viewMatrix);
			uiBatch->setProjMatrix(this->_projMatrix);
			uiBatch->setViewport(&this->_viewport);
			uiBatch->setScissor(&this->_scissor);
			uiBatch->setTime(GfxRendererContext::time);
			this->_uiBatches.push_back(uiBatch);
		}
		else
		{
			GfxRendererInstance *uiBatch = this->_uiBatches.back();
			if (!material->equals(uiBatch->getMaterial()) || !mesh->equals(uiBatch->getMesh()))
			{
				const GfxRendererState &pipelineState = material->getRendererState();
				GfxPipeline *pipeline = this->_renderer->getPipeline(pipelineState, this->_pass->getName());
				// 创建新的ui批次
				uiBatch = new GfxRendererInstance(this->_device, this->_renderer);
				uiBatch->init(pipeline, material, mesh);
				uiBatch->setCameraPos(this->_cameraPos);
				uiBatch->setViewMatrix(this->_viewMatrix);
				uiBatch->setProjMatrix(this->_projMatrix);
				uiBatch->setViewport(&this->_viewport);
				uiBatch->setScissor(&this->_scissor);
				uiBatch->setTime(GfxRendererContext::time);
				this->_uiBatches.push_back(uiBatch);
			}
		}
		GfxRendererInstance *batch = this->_uiBatches.back();
		batch->addObject(material->getInstanceData());
	}
	void GfxRendererCamera::_submitRendererTargetObjectModel(GfxMaterial *material, GfxMesh *mesh)
	{
		if (material->getRendererState().type == GfxRendererType::_Opaque)
		{
			this->_submitRendererTargetObjectOpaqueModel(material, mesh);
		}
		else
		{
			this->_submitRendererTargetObjectTransparentModel(material, mesh);
		}
	}
	void GfxRendererCamera::_submitRendererTargetObjectOpaqueModel(GfxMaterial *material, GfxMesh *mesh)
	{
		GfxMaterial *batchMaterial = nullptr;
		for (size_t i = 0; i < this->_3dOpaqueMaterials.size(); i++)
		{
			if (this->_3dOpaqueMaterials[i]->equals(material))
			{
				batchMaterial = this->_3dOpaqueMaterials[i];
				break;
			}
		}
		GfxMesh *batchMesh = nullptr;
		for (size_t i = 0; i < this->_3dOpaqueMeshes.size(); i++)
		{
			if (this->_3dOpaqueMeshes[i]->equals(mesh))
			{
				batchMesh = this->_3dOpaqueMeshes[i];
				break;
			}
		}
		// 新增批次材质
		if (batchMaterial == nullptr)
		{
			batchMaterial = material;
			this->_3dOpaqueMaterials.push_back(material);
		}
		// 新增批次网格
		if (batchMesh == nullptr)
		{
			batchMesh = mesh;
			this->_3dOpaqueMeshes.push_back(mesh);
		}
		//更具材质和网格获取是否可合并的渲染批次
		std::string submitKey = batchMaterial->getUuid() + "_" + batchMesh->getUuid() + "_skin_" + std::to_string(material->getSkinDataSizeBytes());
		const std::string baseKey = submitKey;
        for (size_t chunk = 0;; ++chunk) {
            auto found = _3dOpaqueBatches.find(submitKey);
            if (found == _3dOpaqueBatches.end() || found->second->canAddSkinInstance(material->getSkinMatrices().size())) break;
            submitKey = baseKey + "_" + std::to_string(chunk+1);
        }
        auto [it, inserted] = this->_3dOpaqueBatches.try_emplace(submitKey, nullptr);
		// 没有找到,新增一个当前材质和网格的渲染批次
		if (inserted)
		{
			const GfxRendererState &pipelineState = material->getRendererState();
			GfxPipeline *pipeline = this->_renderer->getPipeline(pipelineState, this->_pass->getName());
			// 创建新的ui批次
			it->second = new GfxRendererInstance(this->_device, this->_renderer);
			it->second->init(pipeline, material, mesh);
			it->second->setCameraPos(this->_cameraPos);
			it->second->setViewMatrix(this->_viewMatrix);
			it->second->setProjMatrix(this->_projMatrix);
			it->second->setViewport(&this->_viewport);
			it->second->setScissor(&this->_scissor);
			it->second->setTime(GfxRendererContext::time);
		}
		it->second->addObject(material->getInstanceData(), material->getSkinMatrices());
	}
	void GfxRendererCamera::_submitRendererTargetObjectTransparentModel(GfxMaterial *material, GfxMesh *mesh)
	{
		GfxMaterial *batchMaterial = nullptr;
		for (size_t i = 0; i < this->_3dTransparentMaterials.size(); i++)
		{
			if (this->_3dTransparentMaterials[i]->equals(material))
			{
				batchMaterial = this->_3dTransparentMaterials[i];
				break;
			}
		}
		GfxMesh *batchMesh = nullptr;
		for (size_t i = 0; i < this->_3dTransparentMeshes.size(); i++)
		{
			if (this->_3dTransparentMeshes[i]->equals(mesh))
			{
				batchMesh = this->_3dTransparentMeshes[i];
				break;
			}
		}
		// 新增批次材质
		if (batchMaterial == nullptr)
		{
			batchMaterial = material;
			this->_3dTransparentMaterials.push_back(material);
		}
		// 新增批次网格
		if (batchMesh == nullptr)
		{
			batchMesh = mesh;
			this->_3dTransparentMeshes.push_back(mesh);
		}
		//更具材质和网格获取是否可合并的渲染批次
		std::string submitKey = batchMaterial->getUuid() + "_" + batchMesh->getUuid() + "_skin_" + std::to_string(material->getSkinDataSizeBytes());
		const std::string baseKey = submitKey;
        for (size_t chunk = 0;; ++chunk) {
            auto found = _3dTransparentBatches.find(submitKey);
            if (found == _3dTransparentBatches.end() || found->second->canAddSkinInstance(material->getSkinMatrices().size())) break;
            submitKey = baseKey + "_" + std::to_string(chunk+1);
        }
        auto [it, inserted] = this->_3dTransparentBatches.try_emplace(submitKey, nullptr);
		// 没有找到,新增一个当前材质和网格的渲染批次
		if (inserted)
		{
			const GfxRendererState &pipelineState = material->getRendererState();
			GfxPipeline *pipeline = this->_renderer->getPipeline(pipelineState, this->_pass->getName());
			// 创建新的ui批次
			it->second = new GfxRendererInstance(this->_device, this->_renderer);
			it->second->init(pipeline, material, mesh);
			it->second->setCameraPos(this->_cameraPos);
			it->second->setViewMatrix(this->_viewMatrix);
			it->second->setProjMatrix(this->_projMatrix);
			it->second->setViewport(&this->_viewport);
			it->second->setScissor(&this->_scissor);
			it->second->setTime(GfxRendererContext::time);
		}
		it->second->addObject(material->getInstanceData(), material->getSkinMatrices());
	}

	void GfxRendererCamera::frameRendererBefore()
	{
		// 清理缓存的销毁实例
		for (auto instance : this->_destroyCacheInstances)
		{
			instance->destroy();
			delete instance;
			instance = nullptr;
		}
		this->_destroyCacheInstances.clear();
		// 当前渲染纹理渲染前准备
		if (this->_renderTexture != nullptr)
		{

			this->_renderTexture->frameRendererBefore();
			/*std::cout << "GfxRendererCamera::save rt png" << std::endl;*/
			// this->_renderTexture->saveToFile("render.png");
		}
	}
	void GfxRendererCamera::render(const uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers)
	{
		// std::cout << "GfxRendererCamera::render()" << std::endl;
		VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
		VkFramebuffer framebuffer = VK_NULL_HANDLE;
		if (this->_renderTexture == nullptr)
		{
			commandBuffer = this->_commandBuffers[imageIndex];
			framebuffer = this->_framebuffers[imageIndex];
		}
		else
		{
			commandBuffer = this->_renderTexture->getCommandBuffer();
			framebuffer = this->_renderTexture->getFramebuffer();
		}

		this->_resetCommandBuffer(commandBuffer);
		this->_beginCommandBuffer(commandBuffer);
		this->_beginRenderPass(framebuffer, commandBuffer);
		// 不透明渲染
		for (auto [key, batch] : this->_3dOpaqueBatches)
		{
			// std::cout << "GfxRendererCamera::render 3d opaque key: " << key << std::endl;
			batch->render(commandBuffer);
			this->_destroyCacheInstances.push_back(batch);
		}
		// 透明渲染
		for (auto [key, batch] : this->_3dTransparentBatches)
		{
			// std::cout << "GfxRendererCamera::render 3d transparent key: " << key << std::endl;
			batch->render(commandBuffer);
			this->_destroyCacheInstances.push_back(batch);
		}
	
		// ui 渲染
		for (size_t i = 0; i < this->_uiBatches.size(); i++)
		{
			GfxRendererInstance *batch = this->_uiBatches[i];
			batch->render(commandBuffer);
			this->_destroyCacheInstances.push_back(batch);
		}
		this->_endRenderPass(commandBuffer);
		this->_endCommandBuffer(commandBuffer);
		commandBuffers.push_back(commandBuffer);
		this->_uiBatches.clear();
		this->_3dOpaqueMaterials.clear();
		this->_3dOpaqueMeshes.clear();
		this->_3dOpaqueBatches.clear();
		this->_3dTransparentMaterials.clear();
		this->_3dTransparentMeshes.clear();
		this->_3dTransparentBatches.clear();
	}

	void GfxRendererCamera::frameRendererAfter()
	{
	}
	void GfxRendererCamera::_resetCommandBuffer(VkCommandBuffer commandBuffer)
	{
		VkResult result = this->_device->vkResetCommandBuffer(commandBuffer, 0);
		if (result != VK_SUCCESS)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Failed to reset command buffer");
			return;
		}
	}
	void GfxRendererCamera::_beginCommandBuffer(VkCommandBuffer commandBuffer)
	{
		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		VkResult result = this->_device->vkBeginCommandBuffer(commandBuffer, &beginInfo);
		if (result != VK_SUCCESS)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Failed to begin command buffer");
			return;
		}
	}
	void GfxRendererCamera::_beginRenderPass(VkFramebuffer framebuffer, VkCommandBuffer commandBuffer)
	{
		// 验证 framebuffer 有效性
		if (framebuffer == VK_NULL_HANDLE)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Invalid framebuffer");
			return;
		}

		// 验证 pass 有效
		if (this->_pass == nullptr)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Invalid render pass");
			return;
		}
		if (this->_pass->getVKRenderPass() == VK_NULL_HANDLE)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Invalid Vulkan render pass handle");
			return;
		}
		VkExtent2D extent{};
		extent.width = uint32_t(this->_viewport.width);
		extent.height = uint32_t(this->_viewport.height);
		VkRenderPassBeginInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		renderPassInfo.framebuffer = framebuffer;
		renderPassInfo.renderArea.extent = extent;
		renderPassInfo.renderArea.offset = {0, 0};
		renderPassInfo.renderPass = this->_pass->getVKRenderPass();
		std::vector<VkClearValue> clearValues = {};
		if (this->_renderTexture)
		{
			VkClearValue clearColor{};
			clearColor.color = {{0.0f, 0.0f, 0.0f, 0.0f}};
			clearValues.push_back(clearColor);

			VkClearValue depthClear{};
			depthClear.depthStencil = {1.0f, 0}; /* // 深度=1.0f，模板=0 */
			clearValues.push_back(depthClear);
		}
		else
		{
			VkClearValue clearColor{};
			clearColor.color = {{0.0f, 0.0f, 0.0f, 1.0f}};
			clearValues.push_back(clearColor);
		}
		renderPassInfo.pClearValues = clearValues.data();
		renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
		this->_device->vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
	}
	void GfxRendererCamera::_endRenderPass(VkCommandBuffer commandBuffer)
	{
		this->_device->vkCmdEndRenderPass(commandBuffer);
	}
	void GfxRendererCamera::_endCommandBuffer(VkCommandBuffer commandBuffer)
	{
		VkResult result = this->_device->vkEndCommandBuffer(commandBuffer);
		if (result != VK_SUCCESS)
		{
			LOGE("[BooGfx:GfxRendererCamera]::Failed to end command buffer");
			return;
		}
	}
	void GfxRendererCamera::destroy()
	{

		if (this->_renderTexture != nullptr)
		{
			this->_renderTexture->destroy();
			delete this->_renderTexture;
		}
		for (auto instance : this->_destroyCacheInstances)
		{
			instance->destroy();
			delete instance;
			instance = nullptr;
		}
		this->_destroyCacheInstances.clear();
		this->_renderTexture = nullptr;
		this->_viewport = {};
		this->_scissor = {};
		this->_device = nullptr;
		this->_renderer = nullptr;
		this->_pass = nullptr;
		this->_cleanFramebuffers();
		this->_cleanCommandBuffers();
	}
	GfxRendererCamera::~GfxRendererCamera()
	{
	}
}