# 22　借用数值字段

把进度条绑定到浮点成员。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。标签借用字符串，进度条借用数值。两者使用相同的绑定和通知方式。

## 运行时观察

初始值是 25%，点击后变为 75%。

## 自己改一处

把起始值改成 0.1f。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson22
.\build\bin\lesson22.exe
~~~

[上一课 · 让标签换一个数据源](../lesson21_rebind/README.md)　[下一课 · 从按钮取得数据](../lesson23_button_resource/README.md)
