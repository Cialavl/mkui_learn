# 18　让按钮暂停响应

通过 enabled 改变控件可用性。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。禁用只改变交互，按钮仍保留自己的布局位置。

## 运行时观察

第一次点击后按钮变灰，不能再次点击。

## 自己改一处

加一个恢复按钮，点击后将 enabled 改回 true。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson18
.\build\bin\lesson18.exe
~~~

[上一课 · 改变进度条](../lesson17_progress/README.md)　[下一课 · 把标签绑定到字段](../lesson19_bind_text/README.md)
