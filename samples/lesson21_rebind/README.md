# 21　让标签换一个数据源

用 rebind 改为借用另一个同类型成员。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。两个成员都与业务对象同时存活。换绑会自动通知控件。

## 运行时观察

点击前显示“第一个模型”，点击后显示“第二个模型”。

## 自己改一处

只修改 second，再观察点击前后。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson21
.\build\bin\lesson21.exe
~~~

[上一课 · 字段变化后通知标签](../lesson20_invalidate/README.md)　[下一课 · 借用数值字段](../lesson22_bind_progress/README.md)
