#pragma once
#include <iostream>
#include <regex>
#include <algorithm>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <set>
#include <map>
#include <cstdint>
#include <unordered_map>
#include <sstream>
#include <array>
#include "../base/gfx-type.h"
namespace BooGfx
{
    class GfxManager;
    class GfxDevice;
    class GfxMaterial;
    class GfxMesh;
    class GfxShader;
    class GfxTexture;
    class GfxPipeline;
    class GfxRenderPass;
    class GfxRendererCamera;
    class GfxRenderTexture;
    struct GfxRendererDescriptorSet
    {
        VkDescriptorSet descriptor;
        bool isOccupied = false;
    };
    class GfxRenderer
    {
    private:
        GfxDevice *_device = nullptr;
    private:
        // 缓存数据
        std::map<std::string, GfxRendererCamera *> _renderCameras;
        std::map<std::string, GfxRenderPass *> _renderPasses;
        std::map<std::string, GfxPipeline *> _renderPipelines;
        std::map<std::string, GfxShader *> _renderShaders;
        std::map<std::string, GfxTexture *> _renderTextures;
        std::map<std::string, GfxMesh *> _renderMeshes;
        std::map<std::string, GfxMaterial *> _renderMaterials;

    private:
        //  清除缓存
        std::vector<GfxRendererCamera *> _destroyCacheCameras;
        std::vector<GfxPipeline *> _destroyCachePipelines;
        std::vector<GfxShader *> _destroyCacheShaders;
        std::vector<GfxTexture *> _destroyCacheTextures;
        std::vector<GfxMesh *> _destroyCacheMeshes;
        std::vector<GfxMaterial *> _destroyCacheMaterials;
        void _destroyCache();
        void _clearCache();
    private:
        // 描述符集布局
        VkDescriptorSetLayout _descriptorSetLayoutUI;
        VkDescriptorSetLayout _descriptorSetLayout3D;
        void _initDescriptorSetLayoutUI();
        void _initDescriptorSetLayout3D();

        // 描述符池
        VkDescriptorPool _descriptorPoolUI;
        VkDescriptorPool _descriptorPool3D;
        void _initDescriptorPoolUI();
        void _initDescriptorPool3D();
        std::vector<GfxRendererDescriptorSet> _descriptorSetsUI;
        std::vector<GfxRendererDescriptorSet> _descriptorSets3D;
    private:
        GfxTexture *_defaultTexture = nullptr;
        void _initDefaultTexture();

    public:
        GfxRenderer();
        void init(GfxDevice *device);
        void frameRendererBefore();
        void frameRenderer(const uint32_t imageIndex, std::vector<VkCommandBuffer> &commandBuffers);
        void frameRendererAfter();
        void  cleanSwapChain();
        void resetSwapChain();
        GfxRenderPass *getRenderPass(std::string renderPassId);
        GfxPipeline *getPipeline(const GfxRendererState &pipelineState, const std::string passName);
        GfxShader *getShader(const std::string &uuid);
        VkDescriptorSet getDescriptorSetUI();
        VkDescriptorSet getDescriptorSet3D();
        GfxTexture *getDefaultTexture();
        void addRenderPass(std::string renderPassId, GfxRenderPass *renderPass);

        GfxRendererCamera* createRendererCamera(std::string renderId, std::string passName);
        GfxRendererCamera* createRendererCameraRT(std::string renderId, std::string passName, int width, int height);
        void updateRendererCamera(GfxRendererCamera* camera,
                                  const std::array<float, 16> &viewMatrix,
                                  const std::array<float, 16> &projMatrix,
                                  std::array<float, 4> &cameraPos);
        void submitRendererCameraObject(GfxRendererCamera* camera, GfxMaterial *material, GfxMesh *mesh);
        void updateRendererCameraPriority(std::string renderId, int priority);
        void destroyRendererCamera(std::string renderId);
        /**
         * @brief 创建SPIR-V着色器
         */
        GfxShader *createSpirvShader(const std::string &uuid, const std::vector<uint32_t> &data);
        /**
         * @brief 创建着色器
         *
         * @param shaderName 着色器名称
         * @param buffer 着色器字节码
         */
        GfxShader *createGlslShader(const std::string &uuid, const GfxShaderType shaderType, const std::string &data);
        /**
         * @brief 销毁着色器
         */
        void destroyShader(GfxShader *shader);
        /**
         * @brief 创建网格
         */
        GfxMesh *createMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices);
        /**
         * @brief 创建UI网格
         */
        GfxMesh *createUIMesh(const std::string &meshUuid, const GfxMeshType meshType, const std::vector<float> &vertices, const std::vector<uint32_t> &indices);
        /**
         * @brief 销毁网格
         */
        void destroyMesh(GfxMesh *mesh);
        /**
         * @brief 创建材质
         */
        GfxMaterial *createMaterial(const std::string &materialUuid, const GfxRendererLayer layer); //const GfxRendererType type, const std::string &vert, const std::string &frag
        /**
         * @brief 销毁材质
         */
        void destroyMaterial(GfxMaterial *material);
        /**
         * @brief 创建纹理
         */
        GfxTexture *createTexture(const std::string &uuid, uint32_t width, uint32_t height, uint32_t channels, const GfxTextureType textureType, const std::vector<uint8_t> *pixels, GfxTextureFormat format);
        void addTexture(const std::string& uuid, GfxTexture* texture);
        /**
         * @brief 销毁纹理
         */
        void destroyTexture(GfxTexture *texture);
        ~GfxRenderer();
    };

}