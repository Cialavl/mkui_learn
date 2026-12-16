# 44　复习字段绑定

让同一份纯布局显示状态和进度两个成员。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先只看 TrainingUI，再看 Training::layout() 末尾的两行 bind。这个窗口完全沿用第 19、20、22 课的通知方式。

## 运行时观察

点击后显示“正在训练”，进度变为 40%。

## 自己改一处

把数值改为 0.6f。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson44
.\build\bin\lesson44.exe
~~~

[上一课 · 把计数器拆成多文件](../lesson43_modular_counter/README.md)　[下一课 · 让子窗口发回一条消息](../lesson45_reply/README.md)
