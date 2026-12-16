# 48　固定标签列与弹性输入框

用同一套宽度规则让三行长短不同的字段对齐。

## 结构

~~~text
form
├─ project   [key 148]  [entry ……]
├─ speaker   [key 148]  [entry ……]
└─ folder    [key 148]  [entry ……]
~~~

## 阅读顺序

1. 先读 `layout()`。同级行有各自的 ID，三行内部都可以叫 `key` 和 `entry`。
2. 看 `field` 如何把同一条尺寸规则用到三种行类型。清零行内边距后，左侧才从同一位置开始。
3. 最后看摘要回调。占位文字是提示，`c_str()` 只返回实际输入。

## 观察与排查

1. 把窗口拉宽，三个输入框左边缘保持对齐。
2. 先点预览再填入三项并预览，对比占位文字和用户输入。

## 动手改一处

把标签宽度改为 `.fixedWEm = 8.0f`，比较字号变化时的对齐。

## 文件入口

[main.cpp](src/main.cpp)

单独目标为 `lesson48`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 三任务工作台 · 接入业务](../lesson47_workbench_connected/README.md)　|　[下一课 · 两栏对照与权重切换](../lesson49_weighted_compare/README.md)
