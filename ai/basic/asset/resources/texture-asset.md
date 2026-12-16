# texture-asset.h

[engine/core/asset/texture-asset.h](../../../../engine/core/asset/texture-asset.h)

```cpp
TextureAsset(AssetManager *manager);
TextureAsset(AssetManager *manager, std::string path, std::string name);
void create(int width, int height, int channels, std::vector<uint8_t> pixelsVector, ETextureFormat format);
void createDynamic(int width, int height, int channels, std::vector<uint8_t> pixelsVector, ETextureFormat format);
void create(const unsigned char *data, size_t size,ETextureFormat format);
const int getWidth() const { return _width; }
const int getHeight() const { return _height; }
int channels() const { return _channels; }
BooGfx::GfxTexture *getGfxTexture();
void destroy() override;
~TextureAsset() {}
```
