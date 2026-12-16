# 29　用局部视图访问面板

把可复用的点击行为写进面板自己的 init()。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。每个面板各有一份 Mk::View<TaskPanel> ui。回调捕获当前组件。

## 运行时观察

点中间的开始，只有推理标题改变。

## 自己改一处

让点击后的按钮也变成禁用状态。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson29
.\build\bin\lesson29.exe
~~~

[上一课 · 重复摆放同一种组件](../lesson28_repeat_panel/README.md)　[下一课 · 只给一个组件接业务](../lesson30_connect/README.md)
