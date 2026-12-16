# 01　显示一行文字

让一个标签直接作为窗口根。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。hello 是程序使用的 ID，第二个参数才是用户看到的文字。

## 运行时观察

窗口中出现“你好，MKUI”。

## 自己改一处

把文字换成自己的名字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson01
.\build\bin\lesson01.exe
~~~

[上一课 · 打开一扇空窗口](../lesson00_empty_window/README.md)　[下一课 · 输入一小段文字](../lesson02_text_input/README.md)
