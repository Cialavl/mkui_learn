# 10　沿布局逐层访问

访问一行内部的子控件。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。第一个下标进入 pair，第二个下标在 pair 中选择 right。

## 运行时观察

只有右侧第二个标签文字改变。

## 自己改一处

把下标 right 改成 left。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson10
.\build\bin\lesson10.exe
~~~

[上一课 · 按 ID 选择子项](../lesson09_view_child/README.md)　[下一课 · 按唯一 ID 查找](../lesson11_find/README.md)
