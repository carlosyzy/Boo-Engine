#pragma once
#include <string>
#include <iostream>
#include "core/component/component-register.h"
#include "ui-renderer.h"
#include "core/math/mat4.h"
#include "core/math/vec3.h"
#include "core/math/vec2.h"
#include "core/math/quat.h"
#include "core/math/size.h"
#include "core/math/color.h"
#include "core/font/freetype-mgr.h"
#include "core/font/bmfont-manager.h"



namespace Boo
{

    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class Camera;
    class Size;
    class MeshAsset;
    class BMFontAsset;
    struct BMFontCreateResult;

    class UIBMFontText : public UIRenderer
    {

    private:
        std::wstring _text; // 记录当前设置的文本
        int _fontSize;
        int _lineHeight;
        Color _color;
        bool _isFontTxtFrameHasDirty=false;
    private:
        BMFontAsset *_bmFont;
        BMFontCreateResult _bmFontCreateResult;
        void _createBMFont();
        void _updateBMFontCharacterDatas();
        void _updateTextSize();
    private:
        MaterialAsset *_materialAsset;
        MeshAsset *_meshAsset;
        void _createMaterial();
        void _createDefaultMesh();
      
    public:
        UIBMFontText(std::string name, Node *node, std::string uuid = "");

        void OnAwake() override;
        void OnEnable() override;
        void setBMFont(std::string path);
        void setBMFont(BMFontAsset *bmFont);
        BMFontAsset *getBMFont();
        void setText(const std::string &text);
        void setText(const std::wstring &text);
        void setText(const wchar_t *text);
        const std::wstring &getText();
        void setSize(int fontSize);
        const int &getSize();
        void setLineHeight(int lineHeight);
        const int &getLineHeight();

        void setColor(Color &color);
        void setColor(std::string color);
        void setColor(float r, float g, float b, float a);
        void setAlpha(float alpha);
        void setMaterial(std::string material);
        void setMaterial(MaterialAsset *material);

        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void Render(Camera *camera) override;
        void OnDisable() override;
        void OnDestroy() override;

        ~UIBMFontText() override;
    };
    // 注册宏调用
    REGISTER_COMPONENT(UIBMFontText, "UI BM Font Text Component")
} // namespace Boo
