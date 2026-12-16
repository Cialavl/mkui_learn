# 05　设置外边距

用 margin 把内容整体向内收。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。margin 写在父容器上，作用于整组内容。

## 运行时观察

两个标签和窗口边缘之间留有空间。

## 自己改一处

把 20 改成 60，观察两行之间的距离。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson05
.\build\bin\lesson05.exe
~~~

[上一课 · 把控件纵向排列](../lesson04_column/README.md)　[下一课 · 设置子项间距](../lesson06_spacing/README.md)
