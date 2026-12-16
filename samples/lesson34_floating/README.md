# 34　让子窗口单独浮动

只改变承载方式，保留父子从属关系。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。检查器仍然有同一个父对象。两份业务结构体都不用改。

## 运行时观察

检查器有独立原生窗口。关闭编辑器，检查器也退出。

## 自己改一处

把尺寸改成 420 × 300。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson34
.\build\bin\lesson34.exe
~~~

[上一课 · 把子窗口停靠在右侧](../lesson33_embedded/README.md)　[下一课 · 隐藏后再次显示](../lesson35_hide/README.md)
