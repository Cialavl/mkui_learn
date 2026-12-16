# 37　观察窗口是否仍然存在

用 weak 获得不延长窗口寿命的引用。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。weak() 的结果可以按值捕获。每次使用时都检查目标是否还有效。

## 运行时观察

点击按钮能显示检查器。关闭检查器后再点击，按钮文字会提示它已关闭。

## 自己改一处

先关闭主窗口，观察从属窗口如何退出。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson37
.\build\bin\lesson37.exe
~~~

[上一课 · 关闭按钮只隐藏检查器](../lesson36_close_policy/README.md)　[下一课 · 只发送一条值消息](../lesson38_message/README.md)
