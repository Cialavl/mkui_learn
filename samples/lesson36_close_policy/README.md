# 36　关闭按钮只隐藏检查器

用 onCloseRequest 决定如何处理一次关闭。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。关闭主窗会统一收尾。关闭子窗自身时，只执行这里返回的决定。

## 运行时观察

点检查器标题栏的关闭按钮，再点主窗按钮，可以重新打开。

## 自己改一处

将 Hide 改成 Reject，试试标题栏关闭按钮。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson36
.\build\bin\lesson36.exe
~~~

[上一课 · 隐藏后再次显示](../lesson35_hide/README.md)　[下一课 · 观察窗口是否仍然存在](../lesson37_weak_window/README.md)
