# 13　把计数存进窗口

用一个成员变量保存多次点击的结果。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。count 作为成员与窗口业务对象同时存在，每次点击都会访问同一份数据。

## 运行时观察

连续点三次，文字依次变为 1、2、3。

## 自己改一处

把 ++count 改成 count += 2。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson13
.\build\bin\lesson13.exe
~~~

[上一课 · 响应一次点击](../lesson12_click/README.md)　[下一课 · 在成员函数中取控件](../lesson14_member/README.md)
