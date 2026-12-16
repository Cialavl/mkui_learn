# 32　让三个按钮分别调用不同业务

用泛型 connect 复用同一套按钮处理。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。三个类型各提供自己的 start()。读完父窗口的三条连线，再看组件如何使用类型推导。

## 运行时观察

先点下载，再点训练。两个标题分别来自对应作业，推理保持原样。

## 自己改一处

只改 Inference::start() 的返回值。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson32
.\build\bin\lesson32.exe
~~~

[上一课 · 同一界面按需接线](../lesson31_optional_connection/README.md)　[下一课 · 把子窗口停靠在右侧](../lesson33_embedded/README.md)
