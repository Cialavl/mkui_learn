# 38　只发送一条值消息

用 endpoint<Text>() 把消息交给接收窗口。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先看接收方的 onMessage，再看 main 给发送按钮装上的发送端。返回成功表示已入队。

## 运行时观察

点击发送后，右侧预览变为“你好”。

## 自己改一处

修改发送时的文字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson38
.\build\bin\lesson38.exe
~~~

[上一课 · 观察窗口是否仍然存在](../lesson37_weak_window/README.md)　[下一课 · 把输入变化发给另一个窗口](../lesson39_two_window_echo/README.md)
