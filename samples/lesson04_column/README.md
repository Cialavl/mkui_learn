# 04　把控件纵向排列

用 children 把两个标签放在一列。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。一个窗口仍然只有一个根。两个标签是这个根的直接子项。

## 运行时观察

先显示“上方”，再显示“下方”。

## 自己改一处

交换两个 label 的顺序。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson04
.\build\bin\lesson04.exe
~~~

[上一课 · 同一个类型开两次](../lesson03_two_windows/README.md)　[下一课 · 设置外边距](../lesson05_margin/README.md)
