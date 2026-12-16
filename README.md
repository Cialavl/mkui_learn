# MKUI 学习工程

64 个独立的 C++23 示例。第 00 至 41 课逐个学习接口，第 42 至 47 课串起小应用，第 48 至 63 课按布局、多文件 UI、消息队列和综合项目分组。各课自带入口和源码，可按问题选择起点。

## 按问题选一条路线

| 想解决的问题 | 从哪里开始 | 继续读 |
|---|---|---|
| 一个窗口越写越大，布局文件怎样拆 | [56 录制设置](samples/lesson56_split_form/README.md) 把三个区域分开 | [57 剪辑室](samples/lesson57_nested_studio/README.md) 继续拆分中央编辑区，再看 [58 混音器](samples/lesson58_reusable_mixer/README.md) 怎样复用一整套子布局 |
| 窗口缩小后，哪些区域应该让出空间 | [48 表单](samples/lesson48_aligned_form/README.md) 和 [49 两栏](samples/lesson49_weighted_compare/README.md) | [50 网格](samples/lesson50_responsive_grid/README.md) 到 [55 停靠工作区](samples/lesson55_dock_workspace/README.md) |
| 两扇窗口互相通知，关闭后能否释放 | [59 引用计数实验](samples/lesson59_ownership_lab/README.md) 先观察引用环 | [60 双向请求和回执](samples/lesson60_peer_queue/README.md) 观察析构，再看 [61 重建目标](samples/lesson61_retired_target/README.md) 和 [62 合并进度](samples/lesson62_progress_mailbox/README.md) |
| 怎样把这些机制用在同一个项目 | [63 声音审校室](samples/lesson63_audio_review_desk/README.md) | 分四轮看布局、编辑、后台分析、历史恢复 |

## 先读一扇多文件窗口

以第 57 课为例。先沿着布局树读到一个按钮，再看它怎样修改窗口里的数据。每个链接指向一份独立源文件。

[整窗](samples/lesson57_nested_studio/src/ui/root.cppm) → [主区](samples/lesson57_nested_studio/src/ui/body.cppm) → [中央编辑区](samples/lesson57_nested_studio/src/ui/editor/root.cppm) → [控制条](samples/lesson57_nested_studio/src/ui/editor/transport.cppm) → [“下一秒”的点击处理](samples/lesson57_nested_studio/src/screen.cpp)

[窗口结构体](samples/lesson57_nested_studio/src/screen.cppm) 保留成员数据、`Mk::View<ClipEditor> window` 和无参 `layout()`。同一层的波形卡片和控制条分别写在自己的文件里。外层只决定它们怎样排列。查看[本课的源文件列表](samples/lesson57_nested_studio/CMakeLists.txt)可以看到各层怎样归入同一个目标。

## 第一次运行

全部课程共用正式安装在 `C:/Cpp_Libs/mt/lib/Release/mkui` 的 SDK。CMake 通过 `MKUI_ROOT` 定位 `lib/cmake/mkui/mkuiConfig.cmake`，课程只链接 `Mk::mkui`。学习工程可独立放置，无需框架源码目录。

第 48、49、53、54 课使用 MKUI R12–R16 接口，配套版本为 `imgui_mk` 提交 `ea0b286`。升级时请同时更新 SDK 的模块文件和静态库。

在 Windows 的 VS 18 x64 开发者 PowerShell 中，从本工程根目录执行下面的命令。使用 CMake 4.5、Ninja、MSVC、静态运行库、SDL3 和 Vulkan。

~~~powershell
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release "-DMKLEARN_BIN_DIR:PATH=$PWD/build/release/bin"
cmake --build build/release --target lesson00
.\build\release\bin\lesson00.exe
~~~

上述命令将程序放到 `build/release/bin`，与 Visual Studio 的输出隔离。每课的 `src/main.cpp` 是独立入口。其他课程使用对应的目标名和程序名，例如第 57 课用 `lesson57`。第 46 课提供三任务工作台的纯 UI，第 47 课接入三个模拟任务。多文件课程在各自的 README 中列出建议阅读顺序、观察步骤和一项小练习。

## 打开窗口与输入

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson00 | [打开一扇空窗口](samples/lesson00_empty_window/README.md) | 只看窗口从构造到显示的顺序。 |
| lesson01 | [显示一行文字](samples/lesson01_labels/README.md) | 让一个标签直接作为窗口根。 |
| lesson02 | [输入一小段文字](samples/lesson02_text_input/README.md) | 只观察输入框自己保存的内容。 |
| lesson03 | [同一个类型开两次](samples/lesson03_two_windows/README.md) | 观察同一种窗口的两个实例是否共享输入。 |

## 布局和路径

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson04 | [把控件纵向排列](samples/lesson04_column/README.md) | 用 children 把两个标签放在一列。 |
| lesson05 | [设置外边距](samples/lesson05_margin/README.md) | 用 margin 把内容整体向内收。 |
| lesson06 | [设置子项间距](samples/lesson06_spacing/README.md) | 用 spacing 控制相邻子项的间隔。 |
| lesson07 | [把控件横向排列](samples/lesson07_row/README.md) | 用 row 改变排列方向。 |
| lesson08 | [取得根控件](samples/lesson08_view_root/README.md) | 认识成员视图和框架自动调用的 init()。 |
| lesson09 | [按 ID 选择子项](samples/lesson09_view_child/README.md) | 用 window[] 只更新一个标签。 |
| lesson10 | [沿布局逐层访问](samples/lesson10_path/README.md) | 访问一行内部的子控件。 |
| lesson11 | [按唯一 ID 查找](samples/lesson11_find/README.md) | 在当前静态布局中定位唯一后代。 |

## 事件和状态

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson12 | [响应一次点击](samples/lesson12_click/README.md) | 把按钮的主动作设为一个回调。 |
| lesson13 | [把计数存进窗口](samples/lesson13_counter/README.md) | 用一个成员变量保存多次点击的结果。 |
| lesson14 | [在成员函数中取控件](samples/lesson14_member/README.md) | 让按钮只调用业务成员函数。 |
| lesson15 | [输入后立即回显](samples/lesson15_input_change/README.md) | 用 onChange 接收最新输入。 |
| lesson16 | [保存可变长度文本](samples/lesson16_long_text/README.md) | 让输入框管理可增长的字符串。 |
| lesson17 | [改变进度条](samples/lesson17_progress/README.md) | 观察 0 到 1 之间的数值怎样映射到进度条。 |
| lesson18 | [让按钮暂停响应](samples/lesson18_enabled/README.md) | 通过 enabled 改变控件可用性。 |

## 绑定资源

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson19 | [把标签绑定到字段](samples/lesson19_bind_text/README.md) | 让控件直接读业务成员，布局不用声明资源类型。 |
| lesson20 | [字段变化后通知标签](samples/lesson20_invalidate/README.md) | 普通字符串修改完毕后，让控件重新读取它。 |
| lesson21 | [让标签换一个数据源](samples/lesson21_rebind/README.md) | 用 rebind 改为借用另一个同类型成员。 |
| lesson22 | [借用数值字段](samples/lesson22_bind_progress/README.md) | 把进度条绑定到浮点成员。 |
| lesson23 | [从按钮取得数据](samples/lesson23_button_resource/README.md) | 用 resource() 取得已绑定的对象指针。 |
| lesson24 | [给一个按钮传两份资源](samples/lesson24_multi_resource/README.md) | 用类型选择按钮借用的两个成员。 |

## 拆文件和复用组件

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson25 | [拆出一组兄弟控件](samples/lesson25_fragment/README.md) | 用 fragment 将一组相邻控件放进单独的函数。 |
| lesson26 | [把布局放进另一个文件](samples/lesson26_split_files/README.md) | 把上一课的函数移到一个 C++ 模块。 |
| lesson27 | [定义一个纯界面组件](samples/lesson27_panel/README.md) | 把标题和按钮组合成 TaskPanel。 |
| lesson28 | [重复摆放同一种组件](samples/lesson28_repeat_panel/README.md) | 同一个 TaskPanel 生成三个独立实例。 |
| lesson29 | [用局部视图访问面板](samples/lesson29_local_view/README.md) | 把可复用的点击行为写进面板自己的 init()。 |
| lesson30 | [只给一个组件接业务](samples/lesson30_connect/README.md) | 通过 connect 把窗口持有的 Job 借给面板。 |
| lesson31 | [同一界面按需接线](samples/lesson31_optional_connection/README.md) | 只给第一个面板指定业务对象。 |
| lesson32 | [让三个按钮分别调用不同业务](samples/lesson32_three_jobs/README.md) | 用泛型 connect 复用同一套按钮处理。 |

## 子窗口与消息

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson33 | [把子窗口停靠在右侧](samples/lesson33_embedded/README.md) | 在构造时指定父窗口和内嵌位置。 |
| lesson34 | [让子窗口单独浮动](samples/lesson34_floating/README.md) | 只改变承载方式，保留父子从属关系。 |
| lesson35 | [隐藏后再次显示](samples/lesson35_hide/README.md) | 使用临时隐藏保留编辑内容。 |
| lesson36 | [关闭按钮只隐藏检查器](samples/lesson36_close_policy/README.md) | 用 onCloseRequest 决定如何处理一次关闭。 |
| lesson37 | [观察窗口是否仍然存在](samples/lesson37_weak_window/README.md) | 用 weak 获得不延长窗口寿命的引用。 |
| lesson38 | [只发送一条值消息](samples/lesson38_message/README.md) | 用 endpoint<Text>() 把消息交给接收窗口。 |
| lesson39 | [把输入变化发给另一个窗口](samples/lesson39_two_window_echo/README.md) | 组合输入回调和消息投递，实现两窗实时回显。 |
| lesson40 | [从工作线程发回结果](samples/lesson40_worker/README.md) | 后台线程只持有发送端，界面在 onMessage 中更新。 |

## 页面装配

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson41 | [让框架生成导航](samples/lesson41_page_book/README.md) | 只声明两页及其内容，观察自动装配。 |

## 完整示例分步阅读

| 目标 | 课程 | 本课只看 |
|---|---|---|
| lesson42 | [把计数规则交给模型](samples/lesson42_counter_model/README.md) | 把计数、显示和按钮事件放到各自负责的位置。 |
| lesson43 | [把计数器拆成多文件](samples/lesson43_modular_counter/README.md) | 按模块边界阅读同一个计数器。 |
| lesson44 | [复习字段绑定](samples/lesson44_training_bind/README.md) | 让同一份纯布局显示状态和进度两个成员。 |
| lesson45 | [让子窗口发回一条消息](samples/lesson45_reply/README.md) | 为两个方向分别取得类型化发送端。 |
| lesson46 | [三任务工作台 · 纯 UI](samples/lesson46_workbench_pure/README.md) | 在同一窗口中查看三份任务结构，先确认界面能独立显示。 |
| lesson47 | [三任务工作台 · 接入业务](samples/lesson47_workbench_connected/README.md) | 只跟踪一条训练按钮的调用链。 |

## 布局进阶

第 48、49、50、53、54、63 课采用 `setScalePolicy({})`。字号跟随所在屏幕的 DPI，单独拖动窗口边缘时保持不变。1 em 等于当前有效字号。建议先在第 49 课打开“查看分栏”，再对照其他课程观察窗口变窄时控件怎样调整。

单独构建本轮四个示例可执行 `cmake --build build/release --target lesson48 lesson49 lesson53 lesson54`。

| 目标 | 课程 | 本课重点 |
|---|---|---|
| lesson48 | [固定标签列与弹性输入框](samples/lesson48_aligned_form/README.md) | R13 · 量出最长标签，用滚动区净宽和下拉框所需宽度切换文案。 |
| lesson49 | [两栏对照与权重切换](samples/lesson49_weighted_compare/README.md) | R14 · 调节伸展权重和收缩优先级，区分可点、禁用和完全裁剪。 |
| lesson50 | [随窗口宽度重排的素材墙](samples/lesson50_responsive_grid/README.md) | 按可用宽度和字号计算列数，按钮铺满单元格并保留点击计数。 |
| lesson51 | [自然宽度换行与组合筛选](samples/lesson51_wrap_facets/README.md) | 把多个长度不同的条件摆成标签行，并用交集筛选素材。 |
| lesson52 | [波形与峰值叠层](samples/lesson52_wave_overlay/README.md) | 在同一绘图区叠放曲线与峰值提示，用增益滑块观察削波。 |
| lesson53 | [宽屏三栏与窄屏专注模式](samples/lesson53_adaptive_inspector/README.md) | R12、R15 · 在子窗内贴边绘制字幕预览，按宽高省略，同时保留完整草稿。 |
| lesson54 | [一万条素材与详情联动](samples/lesson54_virtual_library/README.md) | R16 · 在分栏后试排完整、紧凑和纯文字三档，按编号保留选择。 |
| lesson55 | [可浮动的四区工作台](samples/lesson55_dock_workspace/README.md) | 把窗口级停靠与普通控件布局组合起来，在内存中保存和恢复分区。 |

## 把同一扇窗口的布局拆到多个文件

| 目标 | 课程 | 本课重点 |
|---|---|---|
| lesson56 | [一扇窗口拆成三个区域文件](samples/lesson56_split_form/README.md) | 把同一张录制设置表单按可见区域拆成三个独立布局模块。 |
| lesson57 | [把剪辑室的中央布局继续拆开](samples/lesson57_nested_studio/README.md) | 同一扇窗口的九份布局按区域组合，事件和数据更新放在独立实现文件。 |
| lesson58 | [把一份多文件声道布局复用三次](samples/lesson58_reusable_mixer/README.md) | 推子和动作区各自成文件。三个声道共享组件逻辑，各有模型，主输出集中计算。 |

## 消息队列与对象的生命周期

| 目标 | 课程 | 本课重点 |
|---|---|---|
| lesson59 | [先看见循环引用，再切断它](samples/lesson59_ownership_lab/README.md) | 用可观察的生命期实验区分对象互相拥有、单向拥有和消息通信。 |
| lesson60 | [两扇独立窗口互发消息并观察析构](samples/lesson60_peer_queue/README.md) | 用双向请求和回执替代双向拥有，分别观察逻辑关闭、业务析构和迟到投递。 |
| lesson61 | [目标关闭后重建，迟到结果送给谁](samples/lesson61_retired_target/README.md) | 用相同标题反复创建预览窗，保留上一次的发送端，比较代次和投递结果。 |
| lesson62 | [五万次进度更新只排一个待处理通知](samples/lesson62_progress_mailbox/README.md) | 把进度快照与唤醒消息分开，让后台生产速度不再决定窗口队列长度。 |

## 综合项目

| 目标 | 课程 | 本课重点 |
|---|---|---|
| lesson63 | [综合项目 · 声音审校室](samples/lesson63_audio_review_desk/README.md) | 两扇窗口分别设置尺寸下限。通过任务编号与编辑版本处理选区分析和历史恢复。 |
