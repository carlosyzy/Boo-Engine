#include "bmfont-manager.h"
#include "freetype-mgr.h"
#include "log.h"
#include "core/private/platform.h"
#include "core/gfx/gfx-manager.h"
#include "core/util/uuid-util.h"
#include "core/util/fmt-util.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
#include "core/asset/bmfont-asset.h"
#include "core/renderer/ui/ui-bmfont-text.h"

namespace Boo
{
    BMFontManager *BMFontManager::getInstance()
    {
        static BMFontManager _instance;
        return &_instance;
    }
    // 按行分割文本
    // @param text 文本
    // @return 行列表
    std::vector<std::wstring> BMFontManager::splitLines(const std::wstring &text)
    {
        std::vector<std::wstring> lines;
        std::wstringstream ss(text);
        std::wstring line;
        // 按行分割文本
        while (std::getline(ss, line))
        {
            lines.push_back(line);
        }
        // //尾空行的特殊处理。原因：std::getline 有个行为——如果文本以分隔符结尾，最后一个分隔符后面不会再产生一个空行。
        // if (!text.empty() && text.back() == L'\n')
        // {
        //     lines.push_back(L"");
        // }
        return lines;
    }
    float BMFontManager::_parseLineWidth(BMFontAsset *font, const std::wstring &line)
    {
        if (font == nullptr)
        {
            return 0.0f;
        }
        float width = 0.0f;
        for (auto &ch : line)
        {
            if (ch == L' ')
            {
                width += font->getFontSize() / 3.0f;
            }
            else
            {
                width += font->getCharWidth(ch);
            }
        }
        return width;
    }
    void BMFontManager::getTextSize(const std::wstring &text, int fontSize, int lineHeight, BMFontAsset *font, float &width, float &height)
    {
        if (font == nullptr)
        {
            return;
        }
        float _scale = float(fontSize) / float(font->getFontSize());
        width = 0.0f;
        height = 0.0f;
        // 按照行拆分文本
        std::vector<std::wstring> lines = this->splitLines(text);
        for (const auto &line : lines)
        {
            width = std::max<float>(width, this->_parseLineWidth(font, line) * _scale);
        }
        // 行高 = 字体大小 * 行高
        height = std::max<float>(float(lineHeight), float(lines.size()) * float(lineHeight));
    }

    /**
     * @brief 创建BMFontData
     * @param uiBMFontText 文本组件
     * @param createResult 创建结果
     */
    void BMFontManager::create(UIBMFontText *uiBMFontText, BMFontCreateResult &createResult)
    {
        createResult.width = 0.0f;
        createResult.height = 0.0f;
        createResult.characters.clear();
        createResult.texture = nullptr;
        if (uiBMFontText == nullptr)
        {
            return;
        }
        BMFontAsset *font = uiBMFontText->getBMFont();
        if (font == nullptr)
        {
            return;
        }
        // 字体图库文字size
        float _fontSize = float(font->getFontSize());
        // 文本组件显示字体size
        float _textSize = float(uiBMFontText->getSize());
        // 文本组件显示字体行高
        float _textHeight = float(uiBMFontText->getLineHeight());
        // 字体大小缩放比例
        float _scale = _textSize / _fontSize;
        // 文本内容拆分行
        const std::wstring &text = uiBMFontText->getText();
        std::vector<std::wstring> lines = this->splitLines(text);
        // 计算文本宽度
        createResult.width = 0.0f;
        for (const auto &line : lines)
        {
            createResult.width = std::max<float>(createResult.width, this->_parseLineWidth(font, line) * _scale);
        }
        // 行高 = 字体大小 * 行高
        createResult.height = std::max<float>(float(_textHeight), float(lines.size()) * float(_textHeight));

        if (createResult.width <= 0.0f || createResult.height <= 0.0f)
        {
            return;
        }
        for (int lineIndex = 0; lineIndex < lines.size(); ++lineIndex)
        {
            this->_parseLineChars(lineIndex, lines[lineIndex], font, uiBMFontText, createResult);
        }
    }
    void BMFontManager::_parseLineChars(int lineIndex, const std::wstring &line, BMFontAsset *font, UIBMFontText *uiBMFontText, BMFontCreateResult &createResult)
    {
        float &allWidth = createResult.width;
        float &allHeight = createResult.height;
        // 文本组件显示字体size
        float _textSize = float(uiBMFontText->getSize());
        // 文本组件显示字体行高
        float _textHeight = float(uiBMFontText->getLineHeight());
        //=================================================================
        // 字体图库文字size
        float _fontSize = float(font->getFontSize());
        // 字体图库文字行高
        // float _lineHeight = float(font->getLineHeight());
        float _scale = _textSize / _fontSize;
        // 行高 = 字体大小 * 行高
        // _lineHeight = _lineHeight * _scale;
        //=================================================================
        // 默认水平剧中
        float startX = -allWidth / 2.0f;
        // 默认垂直剧中
        float startY = allHeight / 2.0f - _textHeight * lineIndex;

        for (auto &ch : line)
        {
            BMGlyphData glyph = font->getGlyphData(ch);
            if (glyph.id == 0)
            {
                continue;
            }
            if (ch == L' ')
            {
                startX += float(_textSize) / 3.0f;
                continue;
            }
            BMFontPage page = font->getPage(glyph.page);
            TextureAsset *texture = page.texture;
            if (texture == nullptr)
            {
                continue;
            }
            if (createResult.texture == nullptr)
            {
                createResult.texture = texture;
            }
            else if (createResult.texture != texture)
            {
                //不支持多张纹理
                LOGE("[Boo:BMFontManager]::Not support multi texture");
            }
            // 纹理宽度高度
            float textureWidth = texture->getWidth();
            float textureHeight = texture->getHeight();

            BMFontCharacter character{};
            // 文字位置
            character.x = startX + glyph.xoffset * _scale + glyph.width * _scale / 2.0f;
            character.y = startY - (glyph.yoffset * _scale) - glyph.height * _scale / 2.0f;
            // 文字大小
            character.width = glyph.width * _scale;
            character.height = glyph.height * _scale;
            // 文字UV坐标
            character.sourceUVX = glyph.x / textureWidth;
            character.sourceUVY = glyph.y / textureHeight;
            character.sourceUVWidth = glyph.width / textureWidth;
            character.sourceUVHeight = glyph.height / textureHeight;
            createResult.characters.push_back(character);
            startX += glyph.xadvance * _scale;
        }
    }
} // namespace Boo