# 43　把计数器拆成多文件

按模块边界阅读同一个计数器。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。依次打开[窗口](src/counter_window.cppm)、[面板](src/counter_panel.cppm)、[标题](src/header.cppm)、[按钮](src/buttons.cppm)和[模型](src/counter_model.cppm)。一次只读一个文件。

## 运行时观察

仍然能增加、减少、重置。

## 自己改一处

只修改 header.cppm 中的标题。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson43
.\build\bin\lesson43.exe
~~~

[上一课 · 把计数规则交给模型](../lesson42_counter_model/README.md)　[下一课 · 复习字段绑定](../lesson44_training_bind/README.md)
