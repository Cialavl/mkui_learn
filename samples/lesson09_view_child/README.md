# 09　按 ID 选择子项

用 window[] 只更新一个标签。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。从窗口根开始写下标，不需要再写一次 root。

## 运行时观察

第一行不变，第二行显示“已选择第二行”。

## 自己改一处

把下标 last 改成 first。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson09
.\build\bin\lesson09.exe
~~~

[上一课 · 取得根控件](../lesson08_view_root/README.md)　[下一课 · 沿布局逐层访问](../lesson10_path/README.md)
