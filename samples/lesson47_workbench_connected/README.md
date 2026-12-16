# 47　三任务工作台 · 接入业务

只跟踪一条训练按钮的调用链。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。从[工作台](src/workbench.cppm)进入[任务面板](src/task_panel.cppm)，再读[布局](src/task_layout.cppm)和[按钮](src/task_buttons.cppm)。先只看[训练](src/training_job.cppm)，理解后再读[推理](src/inference_job.cppm)、[下载](src/download_job.cppm)和[共用状态](src/task_state.cppm)。

## 运行时观察

依次点训练、推理和下载的开始，分别到 40%、20%、80%。只暂停推理，再重置下载。这里的进度由样例模拟，不会执行下载或训练。

## 自己改一处

在 training_job.cppm 中把 update(40) 改成 update(65)，观察另外两个任务。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson47
.\build\bin\lesson47.exe
~~~

[上一课 · 三任务工作台 · 纯 UI](../lesson46_workbench_pure/README.md)　|　[下一课 · 固定标签列与弹性输入框](../lesson48_aligned_form/README.md)
