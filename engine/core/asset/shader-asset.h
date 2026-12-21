#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <map>
#include <vector>
#include "core/asset/asset.h"
namespace BooGfx
{
    class GfxShader;
}
namespace Boo
{
	/**
     * @brief 着色器类型
     */
    enum class EShaderType:int
    {
        /**
         * @brief 顶点着色器
         */
        Vertex = 0,
        /**
         * @brief 片段着色器
         */
        Fragment = 1,
    };
	class AssetManager;
	class ShaderAsset : public Asset
	{
	private:
		std::string _glslData = "";
		BooGfx::GfxShader *_gfxShader = nullptr;
	protected:
	public:
		ShaderAsset(AssetManager *manager);
		ShaderAsset(AssetManager *manager, std::string path, std::string name);
		void create(const EShaderType type, const std::string &glslData, const std::map<std::string, int> &macros);
		void create(const std::vector<uint32_t> &data);
		void destroy() override;
		~ShaderAsset() {}
	};

} // namespace Boo