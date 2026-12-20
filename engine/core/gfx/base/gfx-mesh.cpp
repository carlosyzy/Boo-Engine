#include "gfx-mesh.h"
#include "log.h"
#include "../gfx-device.h"
namespace BooGfx
{
    GfxMesh::GfxMesh(std::string uuid, GfxDevice *device)
    {
        this->_uuid = uuid;
        this->_device = device;
    }
    void GfxMesh::createUIMesh(GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        this->_isVisible = false;
        this->_meshMode = GfxMeshMode::_UI;
        this->_meshType = meshType;
        if (vertices.size() <= 0)
        {
            LOGE("[BooGfx:GfxMesh]::Create UI mesh failed: vertices list is empty");
            return;
        }
        if (indices.size() <= 0)
        {
            LOGE("[BooGfx:GfxMesh]::Create UI mesh failed: indices list is empty");
            return;
        }
        this->_vertices = vertices;
        this->_indices = indices;
        if (this->_meshType == GfxMeshType::_STATIC)
        {
            this->_createStaticBuffers();
        }
        else
        {
            this->_createDynamicBuffers();
        }
    }
    void GfxMesh::createMesh(GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        this->_isVisible = false;
        this->_meshMode = GfxMeshMode::_3D;
        this->_meshType = meshType;
        if (vertices.size() <= 0 || indices.size() <= 0)
        {
            LOGE("[BooGfx:GfxMesh]::Create mesh failed: vertices or indices list is empty");
            return;
        }
        this->_vertices = vertices;
        this->_indices = indices;
        if (this->_meshType == GfxMeshType::_STATIC)
        {
            this->_createStaticBuffers();
        }
        else
        {
            this->_createDynamicBuffers();
        }
    }

    void GfxMesh::_createStaticBuffers()
    {
        VkDeviceSize vertexDataSize = this->_vertices.size() * sizeof(float);
        VkDeviceSize indexDataSize = this->_indices.size() * sizeof(uint32_t);
        // ========== 第一步：创建 Staging Buffers（CPU 可见） ==========
        // Staging buffers（临时，CPU 可见）
        VkBuffer stagingVertexBuffer, stagingIndexBuffer;
        VkDeviceMemory stagingVertexMemory, stagingIndexMemory;
        VkResult result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &stagingVertexBuffer, &stagingVertexMemory,
            vertexDataSize, this->_vertices.data());
        if (result != VK_SUCCESS)
        {
            // 错误处理
            LOGE("[BooGfx:GfxMesh]::Failed to create staging vertex buffer");
            return;
        }
        result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &stagingIndexBuffer, &stagingIndexMemory,
            indexDataSize, this->_indices.data());
        if (result != VK_SUCCESS)
        {
            // 错误处理
            LOGE("[BooGfx:GfxMesh]::Failed to create staging index buffer");
            // vkDestroyBuffer(device, stagingVertexBuffer, nullptr);
            // vkFreeMemory(device, stagingVertexMemory, nullptr);
            this->_device->vkDestroyBuffer(stagingVertexBuffer, nullptr);
            this->_device->vkFreeMemory(stagingVertexMemory, nullptr);
            return;
        }
        // ========== 第二步：创建目标 Buffers（GPU 显存） ==========
        // 目标 buffers（GPU 显存）
        result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            &this->_vertexBuffer, &this->_vertexMemory,
            vertexDataSize, nullptr);
        if (result != VK_SUCCESS)
        {
            // 错误处理
            LOGE("[BooGfx:GfxMesh]::_createStaticBuffers: create vertex buffer failed");
            // vkDestroyBuffer(device, stagingVertexBuffer, nullptr);
            // vkFreeMemory(device, stagingVertexMemory, nullptr);
            // vkDestroyBuffer(device, stagingIndexBuffer, nullptr);
            // vkFreeMemory(device, stagingIndexMemory, nullptr);
            this->_device->vkDestroyBuffer(stagingVertexBuffer, nullptr);
            this->_device->vkFreeMemory(stagingVertexMemory, nullptr);
            this->_device->vkDestroyBuffer(stagingIndexBuffer, nullptr);
            this->_device->vkFreeMemory(stagingIndexMemory, nullptr);
            return;
        }
        result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            &this->_indexBuffer, &this->_indexMemory,
            indexDataSize, nullptr);
        if (result != VK_SUCCESS)
        {
            // 错误处理
            LOGE("[BooGfx:GfxMesh]::Failed to create index buffer");
            // vkDestroyBuffer(device, this->_vertexBuffer, nullptr);
            // vkFreeMemory(device, this->_vertexMemory, nullptr);
            // vkDestroyBuffer(device, stagingVertexBuffer, nullptr);
            // vkFreeMemory(device, stagingVertexMemory, nullptr);
            // vkDestroyBuffer(device, stagingIndexBuffer, nullptr);
            // vkFreeMemory(device, stagingIndexMemory, nullptr);
            this->_device->vkDestroyBuffer(this->_vertexBuffer, nullptr);
            this->_device->vkFreeMemory(this->_vertexMemory, nullptr);
            this->_device->vkDestroyBuffer(stagingVertexBuffer, nullptr);
            this->_device->vkFreeMemory(stagingVertexMemory, nullptr);
            this->_device->vkDestroyBuffer(stagingIndexBuffer, nullptr);
            this->_device->vkFreeMemory(stagingIndexMemory, nullptr);

            return;
        }
        // ========== 第三步：通过 GPU 复制数据 ==========
        // 通过命令缓冲区从 staging 复制到 GPU
        this->_device->copyBuffer(stagingVertexBuffer, this->_vertexBuffer, vertexDataSize);
        this->_device->copyBuffer(stagingIndexBuffer, this->_indexBuffer, indexDataSize);
        // ========== 第四步：释放 Staging Buffers ==========
        // 释放 staging 资源
        // vkDestroyBuffer(Gfx::_context->getVkDevice(), stagingVertexBuffer, nullptr);
        // vkFreeMemory(Gfx::_context->getVkDevice(), stagingVertexMemory, nullptr);
        // vkDestroyBuffer(Gfx::_context->getVkDevice(), stagingIndexBuffer, nullptr);
        // vkFreeMemory(Gfx::_context->getVkDevice(), stagingIndexMemory, nullptr);
        this->_device->vkDestroyBuffer(stagingVertexBuffer, nullptr);
        this->_device->vkFreeMemory(stagingVertexMemory, nullptr);
        this->_device->vkDestroyBuffer(stagingIndexBuffer, nullptr);
        this->_device->vkFreeMemory(stagingIndexMemory, nullptr);

        this->_isVisible = true;
        this->_indexSize = this->_indices.size();
        // 计算哈希值
        this->_calculateHash();
    }
    void GfxMesh::_createDynamicBuffers()
    {
        VkDeviceSize vertexDataSize = this->_vertices.size() * sizeof(float);
        VkDeviceSize indexDataSize = this->_indices.size() * sizeof(uint32_t);
        VkResult result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &this->_vertexBuffer,
            &this->_vertexMemory,
            vertexDataSize,
            this->_vertices.data());
        if (result != VK_SUCCESS)
        {
            // 错误处理
            return;
        }
        // 索引缓冲区
        result = this->_device->createBuffer1(
            VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &this->_indexBuffer,
            &this->_indexMemory,
            indexDataSize,
            this->_indices.data());
        if (result != VK_SUCCESS)
        {
            // 错误处理
            return;
        }
        this->_isVisible = true;
        this->_indexSize = this->_indices.size();
        // 计算哈希值
        this->_calculateHash();
    }
    void GfxMesh::update(const std::vector<float> &vertices, const std::vector<uint32_t> &indices)
    {
        if (this->_meshType == GfxMeshType::_STATIC)
        {
            return;
        }
        if (vertices.empty())
        {
            return;
        }
        if (indices.empty())
        {
            return;
        }
        if (vertices.size() > this->_vertices.size())
        {
            LOGW("[BooGfx:GfxMesh]::update: the vertex size is greater than the initial size");
            for (int i = 0; i < this->_vertices.size(); i++)
            {
                this->_vertices[i] = vertices[i];
            }
        }
        else
        {
            for (int i = 0; i < vertices.size(); i++)
            {
                this->_vertices[i] = vertices[i];
            }
        }
        if (indices.size() > this->_indices.size())
        {
            LOGW("[BooGfx:GfxMesh]::update: the index size is greater than the initial size");
            for (int i = 0; i < this->_indices.size(); i++)
            {
                this->_indices[i] = indices[i];
            }
            this->_indexSize = this->_indices.size();
        }
        else
        {
            for (int i = 0; i < indices.size(); i++)
            {
                this->_indices[i] = indices[i];
            }
            this->_indexSize = indices.size();
        }

        // 更新顶点数据
        VkDeviceSize vertexDataSize = this->_vertices.size() * sizeof(float);
        void *vertexMapped = nullptr;
        this->_device->vkMapMemory(this->_vertexMemory, 0, vertexDataSize, 0, &vertexMapped);
        memcpy(vertexMapped, this->_vertices.data(), vertexDataSize);
        this->_device->vkUnmapMemory(this->_vertexMemory);

        // 更新索引数据
        VkDeviceSize indexDataSize = this->_indices.size() * sizeof(uint32_t);
        void *indexMapped = nullptr;
        this->_device->vkMapMemory(this->_indexMemory, 0, indexDataSize, 0, &indexMapped);
        memcpy(indexMapped, this->_indices.data(), indexDataSize);
        this->_device->vkUnmapMemory(this->_indexMemory);

        // 计算哈希值
        this->_calculateHash();
    }

    const uint32_t GfxMesh::getIndexCount()
    {
        return this->_indexSize;
    }
    const std::string &GfxMesh::getUuid()
    {
        return this->_uuid;
    }
    VkBuffer GfxMesh::getVertexBuffer()
    {
        return this->_vertexBuffer;
    }
    VkBuffer GfxMesh::getIndexBuffer()
    {
        return this->_indexBuffer;
    }
    void GfxMesh::destroy()
    {
        this->_clearBuffers();
    }

    void GfxMesh::_calculateHash()
    {
        size_t vertexNum = this->_vertices.size() > 1000 ? 1000 : this->_vertices.size();
        this->_vertexHash = this->_vertices.size();
        for (int i = 0; i < vertexNum; i++)
        {
            size_t h = std::hash<float>()(this->_vertices[i]);
            this->_vertexHash ^= h + 0x9e3779b9 + (this->_vertexHash << 6) + (this->_vertexHash >> 2);
        }
        size_t indexNum = this->_indices.size() > 1000 ? 1000 : this->_indices.size();
        this->_indexHash = this->_indices.size();
        for (int i = 0; i < indexNum; i++)
        {
            size_t h = std::hash<uint32_t>()(this->_indices[i]);
            this->_indexHash ^= h + 0x9e3779b9 + (this->_indexHash << 6) + (this->_indexHash >> 2);
        }
    }
    bool GfxMesh::equals(const GfxMesh *mesh) const
    {
        if (mesh == nullptr)
        {
            return false;
        }
        if (this == mesh)
        {
            return true;
        }
        if (_jointIndices != mesh->_jointIndices || _jointWeights != mesh->_jointWeights) return false;
        // 顶点数据不一样，直接返回false
        if (this->_vertices.size() != mesh->_vertices.size())
        {
            return false;
        }
        // 索引数据不一样，直接返回false
        if (this->_indices.size() != mesh->_indices.size())
        {
            return false;
        }
        if (this->_indexSize != mesh->_indexSize)
        {
            return false;
        }
        if (this->_indexHash != mesh->_indexHash)
        {
            return false;
        }
        if (this->_vertexHash != mesh->_vertexHash)
        {
            return false;
        }

        size_t indicesStep = ceil(this->_indices.size() / 500.0);
        for (int i = 0; i < this->_indices.size(); i += indicesStep)
        {
            if (this->_indices[i] != mesh->_indices[i])
            {
                return false;
            }
        }
        size_t vertexStep = ceil(this->_vertices.size() / 500.0);
        for (int i = 0; i < this->_vertices.size(); i += vertexStep)
        {
            if (this->_vertices[i] != mesh->_vertices[i])
            {
                return false;
            }
        }
        return true;
    }
    void GfxMesh::_clearBuffers()
    {
        if (this->_vertexBuffer != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyBuffer(this->_vertexBuffer, nullptr);
            this->_vertexBuffer = VK_NULL_HANDLE;
        }
        if (_vertexMemory != VK_NULL_HANDLE)
        {
            this->_device->vkFreeMemory(this->_vertexMemory, nullptr);
            this->_vertexMemory = VK_NULL_HANDLE;
        }
        if (this->_indexBuffer != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyBuffer(this->_indexBuffer, nullptr);
            this->_indexBuffer = VK_NULL_HANDLE;
        }
        if (this->_indexMemory != VK_NULL_HANDLE)
        {
            this->_device->vkFreeMemory(this->_indexMemory, nullptr);
            this->_indexMemory = VK_NULL_HANDLE;
        }

        this->_isVisible = false;
    }
    bool GfxMesh::isVisible()
    {
        return this->_isVisible;
    }


    void GfxMesh::setSkinData(const std::vector<uint32_t>& joints, const std::vector<float>& weights)
    {
        _jointIndices = joints;
        _jointWeights = weights;
    }

    const std::vector<uint32_t>& GfxMesh::getJointIndices() const
    {
        return _jointIndices;
    }

    const std::vector<float>& GfxMesh::getJointWeights() const
    {
        return _jointWeights;
    }

    size_t GfxMesh::getVertexCount() const
    {
        return _vertices.size() / 20;
    }

}