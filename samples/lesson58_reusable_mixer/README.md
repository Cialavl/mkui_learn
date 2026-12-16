# 58　把一份多文件声道布局复用三次

推子和动作区各自成文件。三个声道共享组件逻辑，各有模型，主输出集中计算。

## 结构

~~~text
ui/root.cppm
├─ strips
│  ├─ voice ──→ Strip + channels[0]     ui/strip/root.cppm
│  ├─ piano ──→ Strip + channels[1]       ├─ meter.cppm
│  └─ drums ──→ Strip + channels[2]       └─ actions.cppm
└─ master ────→ ui/master.cppm
~~~

## 阅读顺序

1. 从 [声道布局](src/ui/strip/root.cppm) 开始。它不知道自己属于人声还是钢琴。
2. [组件](src/strip.cppm) 按引用接收模型和变更通知。只安装回调，父窗口的 `init` 才首次刷新三路数据。
3. [总布局](src/ui/root.cppm) 选择对应的数组元素。窗口保持无参 `layout()`，在内部把成员交给组合函数。
4. [窗口](src/screen.cppm) 持有模型和通知函数。通知借用本窗，不复制窗口。这里用算术平均演示汇总，不进行真实音频混合。

## 观察与排查

1. 初始三路各为 75%。静音一路后，平均输出应降到 50%。
2. 静音时拖动推子，恢复后观察新值。单路复位只影响所在声道。

## 动手改一处

给动作区加“减半”按钮，并在 Strip 中接线一次。检查三个实例都出现这个动作。

## 文件入口

[main.cpp](src/main.cpp) · [model.cppm](src/model.cppm) · [ui/strip/meter.cppm](src/ui/strip/meter.cppm) · [ui/strip/actions.cppm](src/ui/strip/actions.cppm) · [ui/strip/root.cppm](src/ui/strip/root.cppm) · [strip.cppm](src/strip.cppm) · [ui/master.cppm](src/ui/master.cppm) · [ui/root.cppm](src/ui/root.cppm) · [screen.cppm](src/screen.cppm)

单独目标为 `lesson58`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 把剪辑室的中央布局继续拆开](../lesson57_nested_studio/README.md)　|　[下一课 · 先看见循环引用，再切断它](../lesson59_ownership_lab/README.md)
