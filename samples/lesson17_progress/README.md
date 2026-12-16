# 17　改变进度条

观察 0 到 1 之间的数值怎样映射到进度条。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。修改 value 后框架自动请求重绘。

## 运行时观察

点击后进度条显示为 40%。

## 自己改一处

把 0.4f 改成 0.8f。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson17
.\build\bin\lesson17.exe
~~~

[上一课 · 保存可变长度文本](../lesson16_long_text/README.md)　[下一课 · 让按钮暂停响应](../lesson18_enabled/README.md)
