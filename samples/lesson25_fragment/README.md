# 25　拆出一组兄弟控件

用 fragment 将一组相邻控件放进单独的函数。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。actions() 展开为两个直接子项，不增加容器或一层路径。

## 运行时观察

标题下方有开始和暂停两个按钮，间距统一。

## 自己改一处

给片段再加一个重置按钮。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson25
.\build\bin\lesson25.exe
~~~

[上一课 · 给一个按钮传两份资源](../lesson24_multi_resource/README.md)　[下一课 · 把布局放进另一个文件](../lesson26_split_files/README.md)
