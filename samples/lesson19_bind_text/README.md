# 19　把标签绑定到字段

让控件直接读业务成员，布局不用声明资源类型。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先读 label 初值，再读布局末尾的 bind。绑定的是成员本身，不能传入临时字符串。

## 运行时观察

标签显示“来自数据”，按钮作为界面预览保留。

## 自己改一处

把 status 成员改为另一个字符串。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson19
.\build\bin\lesson19.exe
~~~

[上一课 · 让按钮暂停响应](../lesson18_enabled/README.md)　[下一课 · 字段变化后通知标签](../lesson20_invalidate/README.md)
