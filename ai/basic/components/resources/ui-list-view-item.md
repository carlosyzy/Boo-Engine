# ui-list-view-item.h

[ui-list-view-item.h](../../../../engine/core/components/ui/ui-list-view/ui-list-view-item.h)

```cpp
UIListViewItem(std::string name, Node *node, std::string uuid = "");
~UIListViewItem() override;
void setIndex(int index);
int getIndex();
float getWidth();
float getHeight();
void setIsActive(bool isActive);
bool getIsActive();
void setPosition(float x, float y, float z);
float getX();
float getY();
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
