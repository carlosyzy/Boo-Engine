# Components API

以下声明摘自 `engine/core/components` 下的源码；完整类型定义以所链接头文件为准。

## 3D 模型

[GLBModel 接口与完整示例](glb-model.md)

## 已停用

`tool/ground-grid.h` 的内容和注册宏均已注释，没有可用的公开接口，见 [踩坑记录](pitfalls.md)。

## ui-button.h

[engine/core/components/ui/ui-button.h](../../../../engine/core/components/ui/ui-button.h)

```cpp
UIButton(std::string name, Node *node, std::string uuid = "");
~UIButton() override;
void setType(EUIButtonType type);
void setNormalScale(float x, float y, float z);
void setPressedScale(float x, float y, float z);
void setNormalTexture(std::string texture);
void setPressedTexture(std::string texture);
void setOnClickListener(std::function<void(FNodeTouchEvent &event)> callback);
```

引擎内部接口，由引擎调用，业务不要调用：

```cpp
void OnAwake() override;
void OnEnable() override;
void Update(float deltaTime) override;
void LateUpdate(float deltaTime) override;
void OnDisable() override;
void OnDestroy() override;
```
