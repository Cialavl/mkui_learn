# 31　同一界面按需接线

只给第一个面板指定业务对象。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。第一份描述末尾有 connect，第二份没有。两者共用相同的面板定义。

## 运行时观察

训练按钮可以更新标题。推理按钮只展示外观。

## 自己改一处

把连接从第一个面板移到第二个面板。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson31
.\build\bin\lesson31.exe
~~~

[上一课 · 只给一个组件接业务](../lesson30_connect/README.md)　[下一课 · 让三个按钮分别调用不同业务](../lesson32_three_jobs/README.md)
