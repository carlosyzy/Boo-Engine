# Components 输出说明

- 按钮：节点上抬时触发 `setOnClickListener` 的回调；`Scale` 类型在按下与抬起时切换缩放。
- 滑动条：用户拖动时触发 `setOnProgressChanged`，`progress` 取值 0 到 1；`setProgress(0.5f)` 只更新显示，不触发回调。
- 遮罩：挂载 `UIInputEventIntercept` 的节点在启用期间拦截触摸，不再传递给下层节点。
- 列表：`initListView(100, 0)` 后按 100 条数据初始化，只为可见区域创建 item；item 进入视口时触发激活回调，离开视口时触发失活回调；`item->getIndex()` 返回当前绑定的索引。
