# 39　把输入变化发给另一个窗口

组合输入回调和消息投递，实现两窗实时回显。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先学 15、16 和 38 课。输入框只把文字复制进消息，预览窗自行更新控件。

## 运行时观察

在主窗输入文字，浮动预览显示相同内容。关闭预览后仍能输入。

## 自己改一处

把预览改成停靠在主窗右侧。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson39
.\build\bin\lesson39.exe
~~~

[上一课 · 只发送一条值消息](../lesson38_message/README.md)　[下一课 · 从工作线程发回结果](../lesson40_worker/README.md)
