# 20　字段变化后通知标签

普通字符串修改完毕后，让控件重新读取它。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。回调先修改成员，接着让借用这个字段的控件失效。无需每帧检查模型。

## 运行时观察

点击后从“等待开始”变为“运行中”。

## 自己改一处

修改回调里的状态文字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson20
.\build\bin\lesson20.exe
~~~

[上一课 · 把标签绑定到字段](../lesson19_bind_text/README.md)　[下一课 · 让标签换一个数据源](../lesson21_rebind/README.md)
