# 42　把计数规则交给模型

把计数、显示和按钮事件放到各自负责的位置。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。这是一课复习。按布局、模型、init()、refresh() 的顺序阅读，入口使用类型别名。

## 运行时观察

点增加两次、减少一次、重置，读数为 1、2、1、0。

## 自己改一处

只改模型中的 reset，让重置值变为 10。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson42
.\build\bin\lesson42.exe
~~~

[上一课 · 让框架生成导航](../lesson41_page_book/README.md)　[下一课 · 把计数器拆成多文件](../lesson43_modular_counter/README.md)
