# 45　让子窗口发回一条消息

为两个方向分别取得类型化发送端。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先沿 Open 的方向读一遍，再沿 SetStatus 的方向读一遍。两个发送端都不会延长目标的寿命。

## 运行时观察

点击主窗打开训练窗。主窗收到回执后改变文本。关闭训练窗再点一次，可重复打开。

## 自己改一处

只改 SetStatus 的回执文字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson45
.\build\bin\lesson45.exe
~~~

[上一课 · 复习字段绑定](../lesson44_training_bind/README.md)　[下一课 · 三任务工作台 · 纯 UI](../lesson46_workbench_pure/README.md)
