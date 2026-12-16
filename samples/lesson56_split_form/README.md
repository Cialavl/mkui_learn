# 56　一扇窗口拆成三个区域文件

把同一张录制设置表单按可见区域拆成三个独立布局模块。

## 结构

~~~text
main.cpp → screen.cppm → ui/root.cppm
                         ├─ ui/source.cppm   设备
                         ├─ ui/format.cppm   采样率和声道
                         └─ ui/summary.cppm  格式和容量
~~~

## 阅读顺序

1. 先看 [根布局](src/ui/root.cppm)。这里只排列三个子布局，不在这里写具体按钮。
2. 在 [格式区域](src/ui/format.cppm) 找 `format → channels → two`，再到 [窗口](src/screen.cppm) 找同一路径的回调。
3. [摘要区域](src/ui/summary.cppm) 返回卡片。`window["summary"_id].child` 才是承载结果的列。
4. 每个布局文件导出一个有定义的 `auto layout()`。模块名决定导入关系，文件清单见 [CMakeLists.txt](CMakeLists.txt)。

## 观察与排查

1. 点击 24 kHz 和单声道，理论容量约 2.75 MiB/分钟。
2. 切换 48 kHz 和立体声，约 10.99 MiB/分钟。摘要只做估算，不调用录音设备。

## 动手改一处

给格式区增加 96 kHz。只改格式布局和窗口接线，根布局无需修改。

## 文件入口

[main.cpp](src/main.cpp) · [ui/source.cppm](src/ui/source.cppm) · [ui/format.cppm](src/ui/format.cppm) · [ui/summary.cppm](src/ui/summary.cppm) · [ui/root.cppm](src/ui/root.cppm) · [screen.cppm](src/screen.cppm)

单独目标为 `lesson56`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 可浮动的四区工作台](../lesson55_dock_workspace/README.md)　|　[下一课 · 把剪辑室的中央布局继续拆开](../lesson57_nested_studio/README.md)
