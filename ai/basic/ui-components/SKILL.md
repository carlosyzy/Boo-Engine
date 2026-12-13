---
name: ui-components
description: 使用engine内的UIButton、UISlider和UIInputEventIntercept实现通用UI交互。
---

# 引擎UI交互组件

组件均在Boo命名空间，头文件位于core/components/ui。
UIButton的setOnClickListener接收FNodeTouchEvent&，抬起时触发；支持Scale/Image反馈，静态布局仍用节点setSize。
UISlider默认纵向，滑块子节点名默认为bar；setProgress钳制到0..1且不触发回调，用户拖动触发setOnProgressChanged。
UIInputEventIntercept拦截节点触摸，启停时管理监听，用于阻止事件传递给下层节点。

- [API与源码](resources/api.md)
- [示例](resources/example.md)
