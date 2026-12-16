# 24　给一个按钮传两份资源

用类型选择按钮借用的两个成员。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。这里两个类型各出现一次。相同类型出现多次时可用 resource<0>() 和 resource<1>() 区分位置。

## 运行时观察

每点一次，显示批次号加一。

## 自己改一处

把前缀改成“训练轮数 ”。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson24
.\build\bin\lesson24.exe
~~~

[上一课 · 从按钮取得数据](../lesson23_button_resource/README.md)　[下一课 · 拆出一组兄弟控件](../lesson25_fragment/README.md)
