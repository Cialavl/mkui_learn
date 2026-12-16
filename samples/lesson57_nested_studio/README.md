# 57　把剪辑室的中央布局继续拆开

同一扇窗口的九份布局按区域组合，事件和数据更新放在独立实现文件。

## 结构

~~~text
ui/root.cppm                    整窗纵排
├─ toolbar.cppm                 顶部工具栏
├─ body.cppm                    主区横排
│  ├─ library.cppm              左侧素材库
│  ├─ editor/root.cppm          中央纵排
│  │  ├─ editor/wave.cppm       波形卡片
│  │  └─ editor/transport.cppm  进度和跳转按钮
│  └─ inspector.cppm            右侧属性
└─ footer.cppm                  底部状态
~~~

## 阅读顺序

1. 只读 [整窗](src/ui/root.cppm)、[主区](src/ui/body.cppm)、[中央](src/ui/editor/root.cppm)。可以先在纸上画出行列关系。
2. 看 [波形](src/ui/editor/wave.cppm) 和 [控制条](src/ui/editor/transport.cppm)。这两份布局互不导入，也不需要知道外层窗口类型。
3. [窗口声明](src/screen.cppm) 必须让调用方看见 `layout()` 的函数体，从而推导类型。[实现单元](src/screen.cpp) 只定义有明确返回类型的成员。
4. 跟踪一次“下一秒”。`body → editor → transport → keys → next` 调用 `seek`，后者限制游标并刷新中央、右栏和底栏。

## 沿一个按钮学会拆布局

假设需要改“下一秒”按钮。把文件路径、布局函数和控件路径对应起来，就能确定改动范围。

| 找到的层级 | 布局文件 | 负责的内容 |
|---|---|---|
| 窗口根 | [ui/root.cppm](src/ui/root.cppm) | `EditorUI::layout()` 把工具栏、主区、状态栏纵向排列 |
| `body` | [ui/body.cppm](src/ui/body.cppm) | `EditBody::layout()` 把素材库、编辑区、属性栏横向排列 |
| `editor` | [ui/editor/root.cppm](src/ui/editor/root.cppm) | `EditCenter::layout()` 决定波形和控制条的上下关系 |
| `transport → keys → next` | [ui/editor/transport.cppm](src/ui/editor/transport.cppm) | `TransportUI::layout()` 声明进度条和整排按钮 |
| 点击后的行为 | [screen.cpp](src/screen.cpp) | `ClipEditor::init()` 绑定事件，`seek(1)` 修改游标 |

控件的路径由父子结构决定。把同一段 Builder 移入另一个文件，保留原有 ID 和嵌套层级，路径就保持不变。文件夹和模块名不会自动增加一层控件。

~~~cpp
auto& keys = window["body"_id]["editor"_id]["transport"_id]["keys"_id];
keys["next"_id].onClick([this] { seek(1); });
~~~

如果要把整排按钮再拆成 `ui/editor/keys.cppm`，先把 `row("keys"_id)` 及其三个子按钮原样移到 `KeysUI::layout()`，用 `export module edit.keys;` 声明该文件。然后在控制条模块导入 `edit.keys`，把原来的 `row(...)` 换成 `KeysUI::layout()`。最后在[本课的源文件列表](CMakeLists.txt)登记新文件。只由上层布局导入它的直接子布局，按钮模块不用导入窗口。

这里的 `layout()` 使用 `auto` 推导返回类型。调用它的上层模块要能看到函数定义，因此布局函数体保留在 `.cppm` 中。带有明确返回类型的 `init()`、`seek()` 等成员可以单独放在 `.cpp` 中。业务窗口继续使用 `Mk::View<ClipEditor>`。拆文件后，控件类型仍由最终的布局推导。

## 观察与排查

1. 三个素材分别保留自己的增益和位置。把旁白调到第 3 秒，切换配乐再回到旁白。
2. 专注模式隐藏两侧，继续跳转后再显示两侧。
3. 增益拉大时观察峰值超限提示。本例使用合成曲线，不读取音频文件。

## 动手改一处

把“最后一秒”按钮添加到控制条文件，在 screen.cpp 中把游标设到素材末尾。根布局和中央布局都不用改。

## 文件入口

[main.cpp](src/main.cpp) · [ui/toolbar.cppm](src/ui/toolbar.cppm) · [ui/library.cppm](src/ui/library.cppm) · [ui/editor/wave.cppm](src/ui/editor/wave.cppm) · [ui/editor/transport.cppm](src/ui/editor/transport.cppm) · [ui/inspector.cppm](src/ui/inspector.cppm) · [ui/footer.cppm](src/ui/footer.cppm) · [ui/editor/root.cppm](src/ui/editor/root.cppm) · [ui/body.cppm](src/ui/body.cppm) · [ui/root.cppm](src/ui/root.cppm) · [screen.cppm](src/screen.cppm) · [screen.cpp](src/screen.cpp)

单独目标为 `lesson57`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 一扇窗口拆成三个区域文件](../lesson56_split_form/README.md)　|　[下一课 · 把一份多文件声道布局复用三次](../lesson58_reusable_mixer/README.md)
