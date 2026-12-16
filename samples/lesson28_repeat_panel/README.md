# 28　重复摆放同一种组件

同一个 TaskPanel 生成三个独立实例。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。先看父窗口的三个位置 ID，再看每份局部布局内共用的 start。

## 运行时观察

三个面板有独立标题，内部按钮同名也能正常显示。

## 自己改一处

再摆一个导出面板，给它单独的 ID。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson28
.\build\bin\lesson28.exe
~~~

[上一课 · 定义一个纯界面组件](../lesson27_panel/README.md)　[下一课 · 用局部视图访问面板](../lesson29_local_view/README.md)
