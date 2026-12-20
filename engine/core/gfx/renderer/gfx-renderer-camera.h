#pragma once
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_map>
#include <map>
#include <array>
#include <cstdint>
#include "../base/gfx-type.h"
/**
 * @brief 渲染相机
 * 渲染相机是将一个渲染相机下所有可见的对象渲染到一个渲染目标上
 */
namespace BooGfx
{
    class GfxDevice;
    class GfxRenderer;
    class GfxMaterial;
    class GfxMesh;
    class GfxRenderPass;
    class GfxRendererInstance;
    class GfxRenderTexture;
    class GfxRendererCamera
    {
    private:
        std::string _cameraId;
        GfxDevice *_device;
        GfxRenderer *_renderer;
        GfxRenderPass *_pass;
        VkViewport _viewport;
        VkRect2D _scissor;
        /**
         * @brief 优先级
         */
        int _priority = 0;
        /**
         * @brief 视图矩阵
         */
        std::array<float, 16> _viewMatrix;
        /**
         * @brief 投影矩阵
         */
        std::array<float, 16> _projMatrix;
        /**
         * @brief 相机位置
         */
        std::array<float, 4> _cameraPos;
        /**
         * @brief 渲染目标
         */
        GfxRenderTexture *_renderTexture;
        void _createRenderTexture(int width, int height);
        void _cleanRenderTexture();
        void _resetRenderTexture();

        // 帧缓冲区:它连接了渲染通道（Render Pass） 和交换链图像（Swap Chain Images）
        std::vector<VkFramebuffer> _framebuffers;
        // 命令缓冲区是用于记录和执行 GPU 命令的内存块。在 Vulkan 中，几乎所有渲染操作都需要通过命令缓冲区来执行。
        std::vector<VkCommandBuffer> _commandBuffers;
        void _createFramebuffers();
        void _createCommandBuffers();
        void _cleanFramebuffers();
        void _cleanCommandBuffers();

        // UI渲染批次
        std::vector<GfxRendererInstance *> _uiBatches;
        void _submitRendererTargetObjectUI(GfxMaterial *material, GfxMesh *mesh);
        
        // 3D渲染批次
        void _submitRendererTargetObjectModel(GfxMaterial *material, GfxMesh *mesh);
        // 3D不透明渲染批次
        std::vector<GfxMesh *> _3dOpaqueMeshes;
        std::vector<GfxMaterial *> _3dOpaqueMaterials;
        std::map<std::string, GfxRendererInstance *> _3dOpaqueBatches;
        void _submitRendererTargetObjectOpaqueModel(GfxMaterial *material, GfxMesh *mesh);
        // 3D透明渲染批次
        std::vector<GfxMesh *> _3dTransparentMeshes;
        std::vector<GfxMaterial *> _3dTransparentMaterials;
        std::map<std::string, GfxRendererInstance *> _3dTransparentBatches;
        void _submitRendererTargetObjectTransparentModel(GfxMaterial *material, GfxMesh *mesh);
        std::vector<GfxRendererInstance *> _destroyCacheInstances;
        void _cleanRendererBatches();

        /**
         * @brief 重置命令缓冲区
         * 渲染第一步
         */
        void _resetCommandBuffer(VkCommandBuffer commandBuffer);
        /**
         * @brief 开始命令缓冲区
         * 渲染第二步
         */
        void _beginCommandBuffer(VkCommandBuffer commandBuffer);
        /**
         * @brief 开始渲染传递
         * 渲染第三步
         */
        void _beginRenderPass(VkFramebuffer framebuffer, VkCommandBuffer commandBuffer);
        /**
         * @brief 结束渲染传递
         * 渲染第四步
         */
        void _endRenderPass(VkCommandBuffer commandBuffer);
        /**
         * @brief 结束命令缓冲区
         * 渲染第五步
         */
        void _endCommandBuffer(VkCommandBuffer commandBuffer);
        /**
         * @brief 重置呈现视口和裁剪矩形
         */
        void _resetPresentViewportScissor();
        void _resetOffScreenViewportScissor();

    public:
        GfxRendererCamera(std::string cameraId, GfxDevice *device, GfxRenderer *renderer, GfxRenderPass *pass);
        GfxRendererCamera(std::string cameraId, GfxDevice *device, GfxRenderer *renderer, GfxRenderPass *pass, int width, int height);

        void init();
        void setPriority(int priority);
        int getPriority() const;
        GfxRenderTexture *getRenderRT();
        void resize(int width, int height);
        void updateRendererTarget(const std::array<float, 16> &viewMatrix,
                                  const std::array<float, 16> &projMatrix,
                                  std::array<float, 4> &cameraPos);
        void submitRendererTargetObject(GfxMaterial *material, GfxMesh *mesh);
        void frameRendererBefore();
        void render(const uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers);
        void frameRendererAfter();
        void cleanSwapChain();
        void resetSwapChain();
        void destroy();
        ~GfxRendererCamera();
    };
}