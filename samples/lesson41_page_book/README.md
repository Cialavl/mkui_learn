# 41　让框架生成导航

只声明两页及其内容，观察自动装配。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。框架创建导航并清理映射，无需手动注册页。不同页面中的标签可以同名。

## 运行时观察

点击导航中的概览和详情，主内容随选择更新。

## 自己改一处

添加第三个 page，给它独立的位置 ID。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson41
.\build\bin\lesson41.exe
~~~

[上一课 · 从工作线程发回结果](../lesson40_worker/README.md)　[下一课 · 把计数规则交给模型](../lesson42_counter_model/README.md)
