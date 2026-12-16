# 27　定义一个纯界面组件

把标题和按钮组合成 TaskPanel。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。组件关心自身内容。父窗口通过 component 指定它在父布局中的 ID。

## 运行时观察

看见训练标题和一个开始按钮。按钮暂未连接业务。

## 自己改一处

把实例标题改成“推理”。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson27
.\build\bin\lesson27.exe
~~~

[上一课 · 把布局放进另一个文件](../lesson26_split_files/README.md)　[下一课 · 重复摆放同一种组件](../lesson28_repeat_panel/README.md)
