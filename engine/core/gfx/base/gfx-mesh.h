#pragma once
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <cstdint>
#include <array>
#include <cmath>
#include "./gfx-type.h"
namespace BooGfx
{
    class GfxDevice;
    class GfxMesh
    {
    private:
        std::string _uuid;
        GfxDevice *_device = nullptr;
        /**
         * 网格类型
         * 0:ui网格
         * 1:3d网格
         */
        GfxMeshMode _meshMode;
        /**
         * @brief 网格类型
         * 0:静态网格
         * 1:动态网格
         */
        GfxMeshType _meshType;
        std::vector<float> _vertices;
        std::vector<uint32_t> _indices;
        std::vector<uint32_t> _jointIndices;
        std::vector<float> _jointWeights;
        /**
         * @brief 顶点哈希值
         */
        size_t _vertexHash = 0;
        /**
         * @brief 索引哈希值
         */
        size_t _indexHash = 0;

        bool _isVisible = true;
        uint32_t _indexSize = 0;

        VkBuffer _vertexBuffer = VK_NULL_HANDLE; /* // 顶点数据Buffer */
        VkBuffer _indexBuffer = VK_NULL_HANDLE;  /* // 顶点index数据buffer */
        VkDeviceMemory _vertexMemory = VK_NULL_HANDLE;
        VkDeviceMemory _indexMemory = VK_NULL_HANDLE;
        void _createStaticBuffers();
        void _createDynamicBuffers();
        void _clearBuffers();
        void _calculateHash();

    public:
        // 后续可以加入网格哈希
        GfxMesh(std::string uuid, GfxDevice *device);
        /**
         * @brief 创建ui网格
         * @param meshMode 网格模式 0:静态网格 1:动态网格
         * @param vertices 顶点数据
         * @param indices 索引数据
         */
        void createUIMesh(GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices);
        /**
         * @brief 创建3d网格
         * @param meshMode 网格模式 0:静态网格 1:动态网格
         * @param vertices 顶点数据
         * @param indices 索引数据
         */
        void createMesh(GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices);
        /**
         * @brief 更新网格数据
         * @param vertices 顶点数据
         * @param indices 索引数据
         */
        void update(const std::vector<float> &vertices, const std::vector<uint32_t> &indices);

        void setSkinData(const std::vector<uint32_t>& joints, const std::vector<float>& weights);
        const std::vector<uint32_t>& getJointIndices() const;
        const std::vector<float>& getJointWeights() const;
        size_t getVertexCount() const;
        VkBuffer getVertexBuffer();
        VkBuffer getIndexBuffer();
        const std::string &getUuid();
        const uint32_t getIndexCount();
        bool isVisible();
        bool equals(const GfxMesh *mesh) const;
        void destroy();
    };
}
