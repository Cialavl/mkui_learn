# 40　从工作线程发回结果

后台线程只持有发送端，界面在 onMessage 中更新。

## 怎么读

从 [main.cpp](src/main.cpp) 开始。接收者沿用第 38 课。工作线程不持有窗口或控件引用。退出时 jthread 请求停止并等待工作线程结束。

## 运行时观察

窗口先显示等待提示，约一秒后显示“计算完成”。

## 自己改一处

把延迟改成两秒，试着在结果到达前关闭窗口。

## 单独构建

按[首页](../../README.md)配置一次后，在学习工程根目录执行下面两行。

~~~powershell
cmake --build build/release --target lesson40
.\build\bin\lesson40.exe
~~~

[上一课 · 把输入变化发给另一个窗口](../lesson39_two_window_echo/README.md)　[下一课 · 让框架生成导航](../lesson41_page_book/README.md)
