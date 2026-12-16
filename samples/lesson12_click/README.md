# 12　响应一次点击

把按钮的主动作设为一个回调。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。init() 负责安装回调。中括号里的 this 让回调能访问当前业务对象。

## 运行时观察

点击前显示“等待开始”，点击后显示“已开始”。

## 自己改一处

改动点击后显示的文字。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson12
.\build\bin\lesson12.exe
~~~

[上一课 · 按唯一 ID 查找](../lesson11_find/README.md)　[下一课 · 把计数存进窗口](../lesson13_counter/README.md)
