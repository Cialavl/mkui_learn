# 02　输入一小段文字

只观察输入框自己保存的内容。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。控件已有编辑缓冲，先不用创建模型或回调。

## 运行时观察

单击输入框并输入文字。最小化再恢复，内容仍在。

## 自己改一处

把容量 64 改成 128。容量按字节计算，包含结尾的空字符。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson02
.\build\bin\lesson02.exe
~~~

[上一课 · 显示一行文字](../lesson01_labels/README.md)　[下一课 · 同一个类型开两次](../lesson03_two_windows/README.md)
