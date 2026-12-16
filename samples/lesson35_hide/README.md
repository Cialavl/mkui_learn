# 35　隐藏后再次显示

使用临时隐藏保留编辑内容。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。工具窗和编辑窗的拥有者在同一作用域。退出时关闭工具窗，隐藏的编辑窗也会结束。

## 运行时观察

输入文字后点击隐藏，第二个窗口的显示按钮能让输入内容重新出现。

## 自己改一处

尝试连续隐藏与显示几次。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson35
.\build\bin\lesson35.exe
~~~

[上一课 · 让子窗口单独浮动](../lesson34_floating/README.md)　[下一课 · 关闭按钮只隐藏检查器](../lesson36_close_policy/README.md)
