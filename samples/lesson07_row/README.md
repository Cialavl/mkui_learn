# 07　把控件横向排列

用 row 改变排列方向。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。横排和纵排的 children 接收相同的布局描述。

## 运行时观察

两个标签一左一右。

## 自己改一处

把 row 改成 column，保留同样的子项。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson07
.\build\bin\lesson07.exe
~~~

[上一课 · 设置子项间距](../lesson06_spacing/README.md)　[下一课 · 取得根控件](../lesson08_view_root/README.md)
