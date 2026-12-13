#pragma once
#include <iostream>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include "./base/gfx-type.h"
class Android;
class MacOS;
class Windows;
class HarmonyOS;

namespace BooGfx
{
	class GfxDevice;
	class GfxRenderer;
	class GfxMaterial;
	class GfxMesh;
	class GfxShader;
	class GfxTexture;
	class GfxRenderTexture;
	class GfxRendererCamera;

	class GfxManager
	{
	private:
		GfxManager(const GfxManager&) = delete;
		GfxManager& operator=(const GfxManager&) = delete;
		GfxManager();
		~GfxManager();

	private:
		GfxDevice* _device = nullptr;
		GfxRenderer* _renderer = nullptr;
		bool _isResetSwapChain = false;
		void _cleanSwapChain();
		void _resetSwapChain();

	public:
		static GfxManager* getInstance();
		void init(PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr,VkInstance vkInstance);
		void setSurface(VkSurfaceKHR surface,int width,int height);
		void destroySurface();
		void resize(int width, int height);
		void update(float dt);
		/**
		 * @brief 创建渲染相机
		 * 上屏
		 * @param renderId 渲染队ID
		 */
		GfxRendererCamera* createRendererCamera(std::string cameraId, std::string passName);
		/**
		 * @brief 创建渲染相机RT
		 * 离屏 用于渲染到纹理
		 * @param cameraId 渲染相机ID
		 * @param passName 渲染Pass名称
		 */
		GfxRendererCamera* createRendererCameraRT(std::string cameraId, std::string passName, int width, int height);
		/**
		 * @brief 更新渲染目标
		 * 上屏
		 * @param renderId 渲染队ID
		 * @param viewMatrix 视图矩阵
		 * @param projMatrix �影矩阵
		 * @param isOnScreen 是否在屏幕上
		 * @param cameraPosition 相机位置
		 */
		void updateRendererCamera(GfxRendererCamera* camera,
			const std::array<float, 16>& viewMatrix,
			const std::array<float, 16>& projMatrix,
			std::array<float, 4>& cameraPos);
		/**
		 * @brief 更新渲染相机优先级
		 * @param cameraId 渲染相机ID
		 * @param priority 优先级
		 */
		void updateRendererCameraPriority(std::string cameraId, int priority);
		/**
		 * @brief 提交渲染数据
		 * 上屏
		 * @param renderId 渲染队ID
		 * @param material 材质
		 * @param mesh 网格
		 */
		void submitRendererCameraObject(GfxRendererCamera* camera, GfxMaterial* material, GfxMesh* mesh);
		/**
		 * @brief 销毁渲染相机
		 * @param cameraId 渲染相机ID
		 */
		void destroyRendererCamera(std::string cameraId);

		/**
		 * @brief 创建GLSL着色器
		 * @param shaderName 着色器名称
		 * @param shaderType 着色器类型
		 * @param data 着色器代码
		 * @return GfxShader*
		 */
		GfxShader* createGlslShader(const std::string& shaderUuid, const GfxShaderType shaderType, const std::string& data);
		/**
		 * @brief 创建SPIRV-V着色器
		 * @param shaderName 着色器名称
		 * @param data 着色器代码
		 * @return GfxShader*
		 */
		GfxShader* createSpirvShader(const std::string& shaderUuid, const std::vector<uint32_t>& data);
		/**
		 * @brief 销毁着色器
		 * @param shader 着色器
		 */
		void destroyShader(GfxShader* shader);
		/**
		 * @brief 创建网格
		 * @param meshUuid 网格UUID
		 * @param meshType 网格类型
		 * @param vertices 顶点数据
		 * @param indices 索引数据
		 * @return GfxMesh*
		 */
		GfxMesh* createMesh(const std::string& meshUuid, GfxMeshType meshType, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		/**
		 * @brief 创建UI网格
		 * @param meshUuid 网格UUID
		 * @param meshType 网格类型
		 * @param vertices 顶点数据
		 * @param indices 索引数据
		 * @return GfxMesh*
		 */
		GfxMesh* createUIMesh(const std::string& meshUuid, GfxMeshType meshType, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		/**
		 * @brief 销毁网格
		 * @param mesh 网格
		 */
		void destroyMesh(GfxMesh* mesh);
		/**
		 * @brief 创建材质
		 * @param materialUuid 材质UUID
		 * @param layer 渲染层 UI/3D
		 * @param type 渲染类型 Opaque/Translucent
		 * @param vert 顶点着色器
		 * @param frag 片元着色器
		 * @return GfxMaterial*
		 */
		GfxMaterial* createMaterial(const std::string& materialUuid, GfxRendererLayer layer);
		/**
		 * @brief 销毁材质
		 * @param material 材质
		 */
		void destroyMaterial(GfxMaterial* material);

		/**
		 * @brief 创建纹理
		 * @param textureUuid 纹理UUID
		 * @param width 宽度
		 * @param height 高度
		 * @param channels 通道数
		 * @param textureType 纹理类型
		 * @param pixels 像素数据
		 * @param format 格式
		 * @return GfxTexture*
		 */
		GfxTexture* createTexture(const std::string& textureUuid, uint32_t width, uint32_t height, uint32_t channels, GfxTextureType textureType, const std::vector<uint8_t>* pixels, GfxTextureFormat format);
		/**
		 * @brief 销毁纹理
		 * @param texture 纹理
		 */
		void destroyTexture(GfxTexture* texture);

		void destroy();
	};
}