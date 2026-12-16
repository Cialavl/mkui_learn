# 30　只给一个组件接业务

通过 connect 把窗口持有的 Job 借给面板。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。窗口负责选择作业。组件把点击转成 start 调用，Job 无需知道按钮 ID。

## 运行时观察

点击开始后，标题由 Job 的执行结果决定。

## 自己改一处

只修改 Job::start() 的结果字符串。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson30
.\build\bin\lesson30.exe
~~~

[上一课 · 用局部视图访问面板](../lesson29_local_view/README.md)　[下一课 · 同一界面按需接线](../lesson31_optional_connection/README.md)
