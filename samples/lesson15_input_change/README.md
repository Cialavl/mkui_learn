# 15　输入后立即回显

用 onChange 接收最新输入。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。事件参数是本次修改后的内容。赋值给标签会复制本次文字。

## 运行时观察

输入一段文字，下面的标签同步显示。

## 自己改一处

给显示文字加上“你好，”。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson15
.\build\bin\lesson15.exe
~~~

[上一课 · 在成员函数中取控件](../lesson14_member/README.md)　[下一课 · 保存可变长度文本](../lesson16_long_text/README.md)
