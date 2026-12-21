# ui-bmfont-text.h

[engine/core/renderer/ui/ui-bmfont-text.h](../../../../engine/core/renderer/ui/ui-bmfont-text.h)

```cpp
UIBMFontText(std::string name, Node *node, std::string uuid = "");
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
~UIBMFontText() override;
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void Render(Camera *camera) override;
void OnDisable() override;
void OnDestroy() override;
```
