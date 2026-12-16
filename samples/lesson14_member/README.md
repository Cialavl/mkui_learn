# 14　在成员函数中取控件

让按钮只调用业务成员函数。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。window 是成员。increase() 无需接收参数也能使用它。

## 运行时观察

连续点击，计数保持累加。

## 自己改一处

在成员函数中把数值前加上“次数”二字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson14
.\build\bin\lesson14.exe
~~~

[上一课 · 把计数存进窗口](../lesson13_counter/README.md)　[下一课 · 输入后立即回显](../lesson15_input_change/README.md)
