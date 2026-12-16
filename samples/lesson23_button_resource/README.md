# 23　从按钮取得数据

用 resource() 取得已绑定的对象指针。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。int* 来自传入的 int 成员。框架在装配时完成借用，在解绑时清空借用。

## 运行时观察

第一次点击显示 1，再按一次显示 2。

## 自己改一处

修改初始计数。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson23
.\build\bin\lesson23.exe
~~~

[上一课 · 借用数值字段](../lesson22_bind_progress/README.md)　[下一课 · 给一个按钮传两份资源](../lesson24_multi_resource/README.md)
