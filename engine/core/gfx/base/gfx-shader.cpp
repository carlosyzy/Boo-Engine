
#include "gfx-shader.h"
#include "../gfx-device.h"
#include "log.h"
namespace BooGfx
{
    GfxShader::GfxShader(const std::string &uuid, GfxDevice *device) : _uuid(uuid), _device(device)
    {
    }

    // 要将着色器字节码在管线上使用，还需要使用VkShaderModule转换
    void GfxShader::createShaderModule(const std::vector<uint32_t> &code)
    {
        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size() * sizeof(uint32_t);
        createInfo.pCode = code.data();
        VkResult result = this->_device->vkCreateShaderModule(&createInfo, nullptr, &this->_shaderModule);
        if (result != VK_SUCCESS){
            LOGE("[BooGfx:GfxShader]::Failed to create shader module %s, result: %d", this->_uuid.c_str(), result);
            return;
        }
    }

    VkShaderModule GfxShader::getShaderModule()
    {
        return this->_shaderModule;
    }

    const std::string &GfxShader::getUuid()
    {
        return this->_uuid;
    }

    void GfxShader::destroy()
    {
        if (this->_shaderModule != VK_NULL_HANDLE)
        {
            this->_device->vkDestroyShaderModule(this->_shaderModule,nullptr);
            this->_shaderModule = VK_NULL_HANDLE;
        }
    }

    GfxShader::~GfxShader()
    {
    }
    // shaderc 编译器编译GLSL着色器为SPIR-V代码
    std::vector<uint32_t> GfxShader::compileShaderGlslToSpirv(const GfxShaderType shaderType, const std::string &cacheKey, const std::string &source, const std::map<std::string, int> &macros)
    {
//        auto startTime = std::chrono::high_resolution_clock::now();
//
//        // 1. 确定阶段
//        shaderc_shader_kind kind;
//        if (shaderType == GfxShaderType::_VERTEX)
//            kind = shaderc_vertex_shader;
//        else if (shaderType == GfxShaderType::_FRAGMENT)
//            kind = shaderc_fragment_shader;
//        // else if (type == "Comp")
//        //     kind = shaderc_compute_shader;
//        else
//        {
//            LOGE("[BooGfx:GfxShader]::Unsupported shader type: %d", shaderType);
//            return {};
//        }
//        // 2. 编译选项
//        shaderc::CompileOptions options;
//        options.SetTargetEnvironment(shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_0);
//        options.AddMacroDefinition("GL_SPIRV", "1");
//        options.AddMacroDefinition("VULKAN", "100");
//        for (const auto &[key, value] : macros)
//            options.AddMacroDefinition(key, std::to_string(value));
//
//#ifdef NDEBUG
//        options.SetOptimizationLevel(shaderc_optimization_level_performance);
//#else
//        options.SetGenerateDebugInfo();
//        options.SetOptimizationLevel(shaderc_optimization_level_zero);
//#endif
//        // 3. 编译
//        shaderc::Compiler compiler;
//        auto result = compiler.CompileGlslToSpv(source, kind, cacheKey.c_str(), options);
//
//        if (result.GetCompilationStatus() != shaderc_compilation_status_success)
//        {
//            LOGE("[BooGfx:GfxShader]::Shader compile failed: %s\nStatus: %d\n%s",
//                 cacheKey.c_str(),
//                 result.GetCompilationStatus(),
//                 result.GetErrorMessage().c_str());
//            return {};
//        }
//
//        if (result.GetNumWarnings() > 0)
//            LOGW("[BooGfx:GfxShader]::Shader warnings [%s]:\n%s",
//                 cacheKey.c_str(), result.GetErrorMessage().c_str());
//
//        auto ms = std::chrono::duration<double, std::milli>(
//                      std::chrono::high_resolution_clock::now() - startTime)
//                      .count();
//        LOGI("[BooGfx:GfxShader]::Compiled shader %s (%zu words) in %.2fms",
//             cacheKey.c_str(),
//             std::distance(result.cbegin(), result.cend()),
//             ms);
//
//        return {result.cbegin(), result.cend()};
        return {};
    }
}
