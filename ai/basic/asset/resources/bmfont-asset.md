# bmfont-asset.h

[engine/core/asset/bmfont-asset.h](../../../../engine/core/asset/bmfont-asset.h)

```cpp
BMFontAsset(AssetManager *manager);
BMFontAsset(AssetManager *manager, std::string path, std::string name);
void create(std::string bmFontContent);
const int getFontSize();
BMGlyphData getGlyphData(wchar_t ch);
BMFontPage getPage(int pageId);
const float getCharWidth(wchar_t ch);
const float getLineHeight();
void destroy() override;
~BMFontAsset();
```
