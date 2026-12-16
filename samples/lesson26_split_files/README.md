# 26　把布局放进另一个文件

把上一课的函数移到一个 C++ 模块。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。第二个文件是 [actions.cppm](src/actions.cppm)。模块导出 actions()，窗口只负责组合。

## 运行时观察

运行结果与上一课相同。

## 自己改一处

只修改 actions.cppm 中的按钮文案。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson26
.\build\bin\lesson26.exe
~~~

[上一课 · 拆出一组兄弟控件](../lesson25_fragment/README.md)　[下一课 · 定义一个纯界面组件](../lesson27_panel/README.md)
