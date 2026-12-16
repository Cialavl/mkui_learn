# 08　取得根控件

认识成员视图和框架自动调用的 init()。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。Mk::View<Demo> 保存本实例的访问入口。等框架装配完布局，init() 才能访问根。

## 运行时观察

标签的最终文字为“已经就绪”。

## 自己改一处

删去 init()，观察布局里写的初值。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson08
.\build\bin\lesson08.exe
~~~

[上一课 · 把控件横向排列](../lesson07_row/README.md)　[下一课 · 按 ID 选择子项](../lesson09_view_child/README.md)
