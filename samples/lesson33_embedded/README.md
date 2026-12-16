# 33　把子窗口停靠在右侧

在构造时指定父窗口和内嵌位置。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。与第 03 课对照。检查器的构造参数里有 editor，关闭父窗口会结束从属窗口。

## 运行时观察

检查器占用主窗口右侧，拖动主窗口会一起移动。

## 自己改一处

把 right(240) 改成 left(180)。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson33
.\build\bin\lesson33.exe
~~~

[上一课 · 让三个按钮分别调用不同业务](../lesson32_three_jobs/README.md)　[下一课 · 让子窗口单独浮动](../lesson34_floating/README.md)
