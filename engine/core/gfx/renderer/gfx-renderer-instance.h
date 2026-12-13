#pragma once
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <cstdint>
#include <array>
#include <chrono>
#include "core/gfx/base/gfx-type.h"
namespace BooGfx
{
    class GfxDevice;
    class GfxRenderer;
    class GfxMaterial;
    class GfxMesh;
    class GfxBuffer;
    class GfxPipeline;
    class GfxRendererInstance
    {
    protected:
        GfxDevice *_device;
        GfxRenderer *_renderer;
        GfxMaterial *_material;
        GfxMesh *_mesh;
        GfxPipeline *_pipeline;
        GfxBuffer *_ubo;
        VkViewport *_viewport;
        VkRect2D *_scissor;
    private:
        /**
         * @brief 实例数量
         */
        int _instanceCount = 0;
        /**
         * @brief 实例数据
         */
        std::vector<char> _instanceDatas;

        std::array<float, 16> _viewMatrix;
        std::array<float, 16> _projMatrix;
        std::array<float, 4> _cameraPos;

    private:
        void _bindUniformBuffer();
        void _bindUIUniformBuffer();
        void _bind3DUniformBuffer();
        void _bindPipeline(VkCommandBuffer queueCommandBuffer);
        void _stencilTest(VkCommandBuffer queueCommandBuffer);
        void _setViewportScissor(VkCommandBuffer queueCommandBuffer); // // 设置视口
        void _bindDescriptorSets(VkCommandBuffer queueCommandBuffer);
        void _bindVertexIndicesBuffers(VkCommandBuffer queueCommandBuffer);
        void _bindPushConstants(VkCommandBuffer queueCommandBuffer);
        void _drawIndexed(VkCommandBuffer queueCommandBuffer);

    public:
        GfxRendererInstance(GfxDevice *device, GfxRenderer *renderer);
        void init(GfxPipeline *pipeline,
                  GfxMaterial *material,
                  GfxMesh *mesh,
                  const std::array<float, 16> &viewMatrix,
                  const std::array<float, 16> &projMatrix,
                  const std::array<float, 4> &cameraPos,
                  VkViewport *viewport,
                  VkRect2D *scissor);
        GfxMaterial *getMaterial() const { return _material; }
        GfxMesh *getMesh() const { return _mesh; }
        void addObject(const std::vector<char> &instanceData);
        void render(VkCommandBuffer queueCommandBuffer);
        void clean();
        void destroy();
        ~GfxRendererInstance();
    };
}