# 00　打开一扇空窗口

只看窗口从构造到显示的顺序。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先读入口中的构造、显示和主循环三行。框架自动调用 layout()，空列只为窗口提供根。

## 运行时观察

标题栏显示“第一扇窗口”，内容区留空。关闭它，主循环结束。

## 自己改一处

改动 title 字符串，再观察标题栏。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson00
.\build\bin\lesson00.exe
~~~

[下一课 · 显示一行文字](../lesson01_labels/README.md)
