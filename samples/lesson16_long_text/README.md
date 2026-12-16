# 16　保存可变长度文本

让输入框管理可增长的字符串。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。与上一课相比，只换用了 inputTextString。

## 运行时观察

输入超过前面固定容量的文字，回显继续变化。

## 自己改一处

调用 setText 设置初值，并在 init() 内为标签设置相同初值。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson16
.\build\bin\lesson16.exe
~~~

[上一课 · 输入后立即回显](../lesson15_input_change/README.md)　[下一课 · 改变进度条](../lesson17_progress/README.md)
