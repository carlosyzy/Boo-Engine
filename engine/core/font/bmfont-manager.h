#pragma once
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <cstdint>
#include <codecvt>
#include <locale>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <cwctype>
#include <ft2build.h>
#include FT_FREETYPE_H
#include "core/math/vec2.h"
#include "core/math/mat4.h"

#define FREETYPE_DEBUG_OUT 0

namespace Boo
{
    class TextureAsset;
    class BMFontAsset;
    class UIBMFontText;

    struct BMFontCharacter
    {
        float x = 0.0f;
        float y = 0.0f;
        float width = 0.0f;
        float height = 0.0f;
        float sourceUVX = 0.0f;
        float sourceUVY = 0.0f;
        float sourceUVWidth = 0.0f;
        float sourceUVHeight = 0.0f;
        Mat4 matrix = Mat4::identity();
        Mat4 uiViewMatrix = Mat4::identity();
    };

    struct BMFontCreateResult
    {
        float width = 0.0f;
        float height = 0.0f;
        std::vector<BMFontCharacter> characters = {};
        TextureAsset *texture = nullptr;
    };

    class BMFontManager
    {
    private:
        BMFontManager(const BMFontManager &) = delete;
        BMFontManager &operator=(const BMFontManager &) = delete;
        BMFontManager() {};
        ~BMFontManager() {};

    private:
        /**
         * 按照行分割文本
         * @param text 文本
         * @return 行列表
         */
        std::vector<std::wstring> splitLines(const std::wstring &text);
        /**
         * 计算每行宽度
         * @param font 字体资产
         * @param line 行文本
         * @return 行宽度
         */
        float _parseLineWidth(BMFontAsset *font, const std::wstring &line);
        /**
         * 解析每行chars
         */
        void _parseLineChars(int lineIndex, const std::wstring &line, BMFontAsset *font, UIBMFontText *uiBMFontText, BMFontCreateResult &createResult);
    public:
        static BMFontManager *getInstance();
        void getTextSize(const std::wstring &text, int fontSize, int lineHeight, BMFontAsset *font, float &width, float &height);
        void create(UIBMFontText *uiBMFontText, BMFontCreateResult &createResult);
    };

} // namespace Boo