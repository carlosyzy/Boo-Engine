# ui-list-view.h

[ui-list-view.h](../../../../engine/core/components/ui/ui-list-view/ui-list-view.h)

```cpp
UIListView(std::string name, Node *node, std::string uuid = "");
~UIListView() override;
void initListView(int dataListSize,int startIndex);
void onCreateItemCallback(std::function<Node2D*()> factory);
void onActivateItemCallback(std::function<void(UIListViewItem* item,int index)> onActivate);
void onDeactivateItemCallback(std::function<void(UIListViewItem* item,int index)> onDeactivate);
void setLayout(EUIListViewLayout layout);
EUIListViewLayout getLayout() const { return _m_layout; }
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
