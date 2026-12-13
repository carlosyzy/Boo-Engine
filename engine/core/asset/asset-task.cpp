
#include "asset-task.h"
#include "log.h"
#include "core/util/json-util.h"
#include "core/asset/asset.h"
#include "core/asset/asset-manager.h"
#include "core/asset/asset-load.h"
#include "core/asset/asset-cache.h"
#include "core/asset/file-loader.h"
#include "core/asset/texture-asset.h"
#include "core/asset/shader-asset.h"
#include "core/asset/material-asset.h"
#include "core/asset/scene-asset.h"
#include "core/asset/asset-manager.h"
#include "core/asset/glb-asset.h"
#include "core/asset/bmfont-asset.h"
#include "core/asset/audio-asset.h"
#include "core/asset/json-asset.h"
#include "core/asset/atlas-asset.h"
#include "core/asset/shader-asset.h"

namespace Boo
{
        AssetTask::AssetTask(AssetManager *manager) : _manager(manager)
        {
                this->_manager = manager;
                this->_request = nullptr;
                this->_assetPath = "";
        }
        void AssetTask::open(const std::string &assetPath, AssetTaskRequest *request)
        {
                this->_assetPath = assetPath;
                this->_request = request;
        }
        Asset *AssetTask::load()
        {
                Asset *asset = nullptr;
                if (this->_assetPath.empty())
                {
                        this->_emitAsyncCallback(nullptr);
                        return nullptr;
                }
                AssetCache *cache = this->_manager->getAssetsCache();
                asset = cache->getAsset(this->_assetPath);
                bool isBuiltin = this->_assetPath.rfind("builtin::", 0) == 0;
                bool isPrivate = this->_assetPath.rfind("private::", 0) == 0;
                if (asset != nullptr || isBuiltin || isPrivate)
                {
                        this->_emitAsyncCallback(asset);
                        return asset;
                }
                if (this->_isTextureAsset(this->_assetPath))
                {
                        asset = this->_createTexture(this->_assetPath);
                }
                else if (this->_isGLSLVertexAsset(this->_assetPath))
                {
                        asset = this->_createGLSLShader(this->_assetPath, EShaderType::Vertex);
                }
                else if (this->_isGLSLFragAsset(this->_assetPath))
                {
                        asset = this->_createGLSLShader(this->_assetPath, EShaderType::Fragment);
                }
                else if (this->_isSPVAsset(this->_assetPath))
                {
                        asset = this->_createSPVShader(this->_assetPath);
                }
                else if (this->_isMaterialAsset(this->_assetPath))
                {
                        asset = this->_createMaterial(this->_assetPath);
                }
                else if (this->_isGLBAsset(this->_assetPath))
                {
                        asset = this->_createGLBAsset(this->_assetPath);
                }
                else if (this->_isBMFontAsset(this->_assetPath))
                {
                        asset = this->_createBMFontAsset(this->_assetPath);
                }
                else if (this->_isAudioAsset(this->_assetPath))
                {
                        asset = this->_createAudioAsset(this->_assetPath);
                }
                else if (this->_isJsonAsset(this->_assetPath))
                {
                        asset = this->_createJsonAsset(this->_assetPath);
                }
                else if (this->_isAtlasAsset(this->_assetPath))
                {
                        asset = this->_createAtlasAsset(this->_assetPath);
                }

                cache->addAsset(this->_assetPath, asset);
                this->_emitAsyncCallback(asset);
                return asset;
        }
        void AssetTask::_emitAsyncCallback(Asset *asset)
        {
                this->_isComplete = true;
                if (this->_request == nullptr)
                {
                        return;
                }
                // 单个资源加载完成
                if (!this->_request->isMultiAsset)
                {
                        this->_request->isComplete = true;
                        if (this->_request->completeCallback0 != nullptr)
                        {
                                this->_request->completeCallback0(asset);
                        }
                        return;
                }
                // 多个资源加载
                //  过程
                this->_request->completeCount++;
                if (this->_request->progressCallback != nullptr)
                {
                        this->_request->progressCallback(this->_request->completeCount, this->_request->totalCount);
                }
                this->_request->assets.push_back(asset);
                if (this->_request->completeCount < this->_request->totalCount)
                {
                        return;
                }
                // 完成
                this->_request->isComplete = true;
                if (this->_request->completeCallback1 != nullptr)
                {
                        this->_request->completeCallback1(this->_request->assets);
                }
        }
        /**
         * @brief 是否是纹理资产
         * @param assetPath 资产路径
         * @return true 是
         * @return false 否
         */
        bool AssetTask::_isTextureAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".png" || assetExtension == ".PNG" || assetExtension == ".jpg" || assetExtension == ".JPG" || assetExtension == ".jpeg" || assetExtension == ".JPEG";
        }
        bool AssetTask::_isGLSLVertexAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".vert" || assetExtension == ".VERT";
        }
        bool AssetTask::_isGLSLFragAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".frag" || assetExtension == ".FRAG";
        }
        bool AssetTask::_isSPVAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".spv" || assetExtension == ".SPV";
        }
        bool AssetTask::_isMaterialAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".mtl" || assetExtension == ".MTL";
        }
        bool AssetTask::_isGLBAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".glb" || assetExtension == ".GLB";
        }
        bool AssetTask::_isBMFontAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".fnt" || assetExtension == ".FNT";
        }
        bool AssetTask::_isAudioAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".mp3" || assetExtension == ".MP3";
                //  || assetExtension == ".MP3" || assetExtension == ".wav" || assetExtension == ".WAV" || assetExtension == ".ogg" || assetExtension == ".OGG"
        }
        bool AssetTask::_isJsonAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".json" || assetExtension == ".JSON";
        }
        bool AssetTask::_isAtlasAsset(const std::string &assetPath)
        {
                std::string assetExtension = std::filesystem::path(assetPath).extension().string();
                return assetExtension == ".atlas" || assetExtension == ".ATLAS";
        }

        Asset *AssetTask::_createTexture(const std::string &assetPath)
        {
                int width = 0;
                int height = 0;
                int channels = 0;
                std::vector<uint8_t> pixels;
                this->_manager->getFileLoader()->loadImage("assets/" + assetPath, pixels, width, height, channels);
                if (pixels.empty())
                {
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                TextureAsset *texture = new TextureAsset(this->_manager, assetPath, name);
                texture->create(width, height, channels, pixels, ETextureFormat::R8G8B8A8_SRGB);
                return texture;
        }
        Asset *AssetTask::_createGLSLShader(const std::string &assetPath, const EShaderType &type)
        {
                // 默认不指出GLSL 语法的shader
                LOGW("[Boo:AssetTask]::not support GLSL shader:%s", assetPath.c_str());
                ShaderAsset *shaderAsset = nullptr;
                  //         std::string glslData = "";
                //         game->getWindows()->loadText(assetPath, glslData);
                //         if (glslData.empty())
                //         {
                //             return nullptr;
                //         }
                //         std::string name = std::filesystem::path(assetPath).filename().string();
                //         ShaderAsset *shaderAsset = new ShaderAsset(assetPath, name);
                //         shaderAsset->create(type, glslData, {});
                //         return shaderAsset;
                return shaderAsset;
        }
        Asset *AssetTask::_createSPVShader(const std::string &assetPath)
        {
                std::vector<uint8_t> bytes = {};
                this->_manager->getFileLoader()->loadBinary("assets/" + assetPath, bytes);
                if (bytes.empty() || bytes.size() % sizeof(uint32_t) != 0)
                {
                        return nullptr;
                }
                std::vector<uint32_t> words(bytes.size() / sizeof(uint32_t));
                std::memcpy(words.data(), bytes.data(), bytes.size());
                std::string name = std::filesystem::path(assetPath).filename().string();
                ShaderAsset *shaderAsset = new ShaderAsset(this->_manager, assetPath, name);
                shaderAsset->create(words);
                return shaderAsset;
        }
        Asset *AssetTask::_createMaterial(const std::string &assetPath)
        {
                std::string materail = "";
                this->_manager->getFileLoader()->loadText("assets/" + assetPath, materail);
                if (materail.empty())
                {
                        return nullptr;
                }
                json materialJson = json::parse(materail);
                if (materialJson.is_null() || !materialJson.is_object() || !materialJson.contains("layer") || !materialJson.contains("type") || !materialJson.contains("vert") || !materialJson.contains("frag"))
                {
                        LOGE("[Boo:AssetTask]::Failed to parse material asset (path: %s)", assetPath.c_str());
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                MaterialAsset *material = new MaterialAsset(this->_manager, assetPath, name);
                material->create(materialJson);
                return material;
        }
        Asset *AssetTask::_createGLBAsset(const std::string &assetPath)
        {
                GLBAsset *glbAsset = nullptr;
                // std::vector<uint8_t> bytes = {};
                // game->getWindows()->loadBinary(assetPath, bytes);
                // if (bytes.empty())
                // {
                //     return nullptr;
                // }
                // std::string name = std::filesystem::path(assetPath).filename().string();
                // GLBAsset *glbAsset = new GLBAsset(assetPath, name);
                // glbAsset->create(bytes);
                return glbAsset;
        }
        Asset *AssetTask::_createBMFontAsset(const std::string &assetPath)
        {
                std::string bmFontContent = "";
                this->_manager->getFileLoader()->loadText("assets/" + assetPath, bmFontContent);
                if (bmFontContent.empty())
                {
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                BMFontAsset *bmFontAsset = new BMFontAsset(this->_manager, assetPath, name);
                bmFontAsset->create(bmFontContent);
                return bmFontAsset;
        }
        Asset *AssetTask::_createAudioAsset(const std::string &assetPath)
        {
                std::vector<uint8_t> bytes;
                this->_manager->getFileLoader()->loadBinary("assets/" + assetPath, bytes);
                if (bytes.empty())
                {
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                AudioAsset *audioAsset = new AudioAsset(this->_manager, assetPath, name);
                audioAsset->create(bytes);
                return audioAsset;
        }
        Asset *AssetTask::_createJsonAsset(const std::string &assetPath)
        {
                std::string jsonContent;
                this->_manager->getFileLoader()->loadText("assets/" + assetPath, jsonContent);
                if (jsonContent.empty())
                {
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                JsonAsset *jsonAsset = new JsonAsset(this->_manager, assetPath, name);
                jsonAsset->create(jsonContent);
                return jsonAsset;
        }

        Asset *AssetTask::_createAtlasAsset(const std::string &assetPath)
        {
                std::string atlasContent;
                this->_manager->getFileLoader()->loadText("assets/" + assetPath, atlasContent);
                if (atlasContent.empty())
                {
                        return nullptr;
                }
                std::string name = std::filesystem::path(assetPath).filename().string();
                AtlasAsset *atlasAsset = new AtlasAsset(this->_manager, assetPath, name);
                atlasAsset->create(atlasContent);
                return atlasAsset;
        }

        bool AssetTask::isComplete()
        {
                return this->_isComplete;
        }

        void AssetTask::destroy()
        {
                this->_isComplete = false;
                this->_request = nullptr;
        }
        AssetTask::~AssetTask()
        {
        }
} // namespace Boo