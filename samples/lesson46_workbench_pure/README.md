# 46　三任务工作台 · 纯 UI

在同一窗口中查看三份任务结构，先确认界面能独立显示。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。从[工作台](src/workbench.cppm)进入[任务面板](src/task_panel.cppm)，再读[布局](src/task_layout.cppm)和[按钮](src/task_buttons.cppm)。本课不导入业务模块。

## 运行时观察

从上到下出现训练、推理和下载。布局和按钮已可见，暂时没有业务动作。

## 自己改一处

改动 task_buttons.cppm 的开始按钮文字，观察三处如何同步变化。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson46
.\build\bin\lesson46.exe
~~~

[上一课 · 让子窗口发回一条消息](../lesson45_reply/README.md)　[下一课 · 三任务工作台 · 接入业务](../lesson47_workbench_connected/README.md)
