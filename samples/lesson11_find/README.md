# 11　按唯一 ID 查找

在当前静态布局中定位唯一后代。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。find 在编译期确定路径。同名后代有多处时请写逐级下标。

## 运行时观察

嵌套的 right 标签显示“找到了”。

## 自己改一处

换成上一课的两级下标，结果应相同。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson11
.\build\bin\lesson11.exe
~~~

[上一课 · 沿布局逐层访问](../lesson10_path/README.md)　[下一课 · 响应一次点击](../lesson12_click/README.md)
