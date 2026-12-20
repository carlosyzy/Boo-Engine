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
        GfxBuffer *_skin3DSSBO = nullptr;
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
        std::vector<std::vector<std::array<float, 16>>> _instanceSkinMatrices;

        size_t _uboSize = 0;
        size_t _skin3DSSBOSizeBytes = 0;

        std::array<float, 16> _viewMatrix;
        std::array<float, 16> _projMatrix;
        std::array<float, 4> _cameraPos;
        std::array<float, 4> _lightDir;
        std::array<float, 4> _lightColor;
        std::array<float, 4> _global;

    private:
        void _bindUniformBuffer();
        void _bindUIUniformBuffer();
        void _bind3DUniformBuffer();
        void _bindPipeline(VkCommandBuffer queueCommandBuffer);
        void _stencilTest(VkCommandBuffer queueCommandBuffer);
        void _setViewportScissor(VkCommandBuffer queueCommandBuffer); // // 设置视口
        void _bindDescriptorSets(VkCommandBuffer queueCommandBuffer);
        void _bindDescriptorSetsUI(VkCommandBuffer queueCommandBuffer);
        void _bindDescriptorSets3D(VkCommandBuffer queueCommandBuffer);

        void _bindVertexIndicesBuffers(VkCommandBuffer queueCommandBuffer);
        void _bindPushConstants(VkCommandBuffer queueCommandBuffer);
        void _drawIndexed(VkCommandBuffer queueCommandBuffer);

    public:
        GfxRendererInstance(GfxDevice *device, GfxRenderer *renderer);
        void init(GfxPipeline *pipeline, GfxMaterial *material, GfxMesh *mesh);
        void setViewMatrix(const std::array<float, 16> &viewMatrix);
        void setProjMatrix(const std::array<float, 16> &projMatrix);
        void setCameraPos(const std::array<float, 4> &cameraPos);
        void setLightDir(const std::array<float, 4> &lightDir);
        void setLightColor(const std::array<float, 4> &lightColor);
        void setViewport(VkViewport *viewport);
        void setScissor(VkRect2D *scissor);
        void setTime(float time);

        GfxMaterial *getMaterial() const;

        GfxMesh *getMesh() const;

        bool canAddSkinInstance(size_t matrixCount) const;
        void addObject(const std::vector<char> &instanceData,
                       const std::vector<std::array<float, 16>> &matrices = {});
        void render(VkCommandBuffer queueCommandBuffer);
        void clean();
        void destroy();
        ~GfxRendererInstance();
    };
} // namespace BooGfx