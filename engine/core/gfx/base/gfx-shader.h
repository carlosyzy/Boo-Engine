#pragma once
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <chrono>
#include "./gfx-type.h"
#include <shaderc/shaderc.hpp>
namespace BooGfx
{
    class GfxDevice;
    class GfxShader
    {
    private:
        GfxDevice *_device = nullptr;
        std::string _uuid;
        VkShaderModule _shaderModule;

    public:
        GfxShader(const std::string &uuid, GfxDevice *device);
        void createShaderModule(const std::vector<uint32_t> &code);
        VkShaderModule getShaderModule();
        const std::string &getUuid();
        void destroy();
        ~GfxShader();

    public:
        static std::vector<uint32_t> compileShaderGlslToSpirv(const GfxShaderType shaderType, const std::string &cacheKey, const std::string &source, const std::map<std::string, int> &macros);
    };

}
