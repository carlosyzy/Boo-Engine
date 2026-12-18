# screen.h

[engine/core/screen/screen.h](../../../../engine/core/screen/screen.h)

```cpp
Screen();
void setDesignFitMode(UIDesignFitMode fitMode);
UIDesignFitMode getDesignFitMode() const;
void resizeLogical(int width, int height);
void resizePhysical(int width, int height);
void resizeDesign(int width, int height);
Mat4& getDesignFitPhysicalMatrix();
Mat4& getLogicalFitDesignMatrix();
int getLogicalWidth() const;
int getLogicalHeight() const;
int getPhysicalWidth() const;
int getPhysicalHeight() const;
int getDesignWidth() const;
int getDesignHeight() const;
void clearFrameTransformFlag();
~Screen();
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
bool hasFrameTransformFlag() const;
```
