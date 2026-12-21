#pragma once
#include <string>
#include "core/renderer/ui/ui-renderer.h"
#include "core/component/component-register.h"
#include "core/math/color.h"
namespace Boo
{
    class Node;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class AtlasAsset;

    enum class ESizeMode
    {
        /**
         * @brief 图片的原始尺寸精灵的大小与节点的大小相同
         */
        Raw,
        /**
         * @brief 自定义精灵的大小
         */
        Custom,
    };

    class UISprite : public UIRenderer
    {
    private:
        /**
         * @brief 精灵的材质
         */
        MaterialAsset *_materialAsset;
        /**
         * @brief 精灵的纹理
         */
        TextureAsset *_textureAsset;
        /**
         * @brief 精灵的图集帧
         */
        AtlasAsset *_atlasAsset;
        UIAtlasFrame _atlasFrame;
        /**
         * @brief 精灵的网格
         */
        MeshAsset *_meshAsset;
        Color _color;
        ESizeMode sizeMode;

        int _asyncTextureId;

        void _createDefaultMaterial();
        void _createDefaultMesh();
        void _resetAtlasFrame();
        void _updateAtlasFrameData(std::string frameName);
        void _cleanAsyncLoadCall();
        void _updateUIViewMatrix();
    public:
        UISprite(std::string name, Node *node, std::string uuid = "");

        void OnAwake() override;
        void OnEnable() override;

        /**
         * @brief 设置渲染器的颜色
         *
         * @param color
         */
        void setColor(Color &color);
        void setColor(std::string color);
        void setAlpha(float alpha);
        void setColor(float r, float g, float b, float a);
        void setSizeMode(ESizeMode sizeMode);

        /**
         * @brief 设置渲染器的纹理
         *
         * @param texture
         */
        void setTexture(std::string path);
        void setTexture(TextureAsset *texture);
        void setTextureAsync(std::string path);

        /**
         * @brief 设置渲染器的图集帧
         * 目前只支持设置默认贴图,也就是第一张纹理,不支持设置其他贴图
         * @param atlasFrame
         */
        void setAtlasFrame(std::string path, std::string frameName);
        void setAtlasFrame(AtlasAsset *atlas, std::string frameName);
        void setAtlasFrameAsync(std::string path, std::string frameName);
        /**
         * @brief 设置渲染器的材质
         *
         * @param material
         */
        void setMaterial(std::string material);
        void setMaterial(MaterialAsset *material);
        MaterialAsset *getMaterial();

        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void Render(Camera *camera) override;
        void OnDisable() override;
        void OnDestroy() override;

        ~UISprite() override;
    };
    REGISTER_COMPONENT(UISprite, "UI Sprite Component")
} // namespace Boo
