# 03　同一个类型开两次

观察同一种窗口的两个实例是否共享输入。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。对照上一课。布局保持一致，入口把同一个类型构造两次。

## 运行时观察

把重叠的窗口拖开。分别输入甲和乙。关闭任何一扇，另一扇仍然可用。

## 自己改一处

再声明并显示第三个实例。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson03
.\build\bin\lesson03.exe
~~~

[上一课 · 输入一小段文字](../lesson02_text_input/README.md)　[下一课 · 把控件纵向排列](../lesson04_column/README.md)
