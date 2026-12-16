# 63　综合项目 · 声音审校室

两扇窗口、十份 UI 布局文件、选区分析和历史回放。通过任务编号与编辑版本分别处理取消和过期结果。

## 结构

~~~text
工作台主窗                                            历史浮窗
┌─ 标题 ─────────────── 专注模式 ─ 分析历史 ─ 重置 ┐    ┌─ 最近 12 条记录 ┐
│ 素材库   │ 波形卡片                      │ 增益 │    │ 编号 / 素材     │
│ 三条音轨 │ 起点 / 终点                   │ 峰值 │    │ 增益 / 峰值     │
│          │ 前半段 / 整段 / 后半段        │ RMS  │    │ 恢复设置 / 隐藏 │
├─ 分析选区 ─ 取消任务 ─ 状态 ─────────────────────┤    └─────────────────┘
└─ 任务进度 ───────────────────────────────────────┘
~~~

## 阅读顺序

建议分四次读。每次只跟一条路径，读到本轮终点就停。使用合成信号，计算真实的选区峰值和均方根，不访问音频设备或磁盘。

### 第一轮 · 先画出主窗

从 [ui/root.cppm](src/ui/root.cppm) 的 `workspace()` 开始。它只组合三个区域。逐层展开 [主区](src/ui/body.cppm) 和 [中央区](src/ui/timeline/root.cppm)。左栏、右栏和控制条都在不同文件中，窗口结构体只返回组装好的布局。

~~~text
desk.ui                         ui/root.cppm
├─ :toolbar                     ui/toolbar.cppm
├─ :body                        ui/body.cppm
│  ├─ :library                  ui/library.cppm
│  ├─ :timeline                 ui/timeline/root.cppm
│  │  ├─ :scope                 ui/timeline/scope.cppm
│  │  └─ :range                 ui/timeline/range.cppm
│  └─ :inspector                ui/inspector.cppm
├─ :footer                      ui/footer.cppm
└─ :history                     ui/history.cppm，供第二扇窗口单独使用
~~~

每个 `export module desk.ui:名字` 都是一个接口分区。上层用 `export import :名字` 组合。业务文件只导入 `desk.ui`。对照第 57 课，那里每个区域有独立的模块名。具体源文件和模块单元在 [CMakeLists.txt](CMakeLists.txt) 中逐项列出。

[入口](src/main.cpp) 的 `configureWindow` 为每扇窗口设置独立缩放策略。文字区域以本窗字号计算，边距和波形保留固定像素。`setMinimumClientSize` 接收两者合计的客户区像素尺寸。字号变化后，只有新旧下限不同才更新窗口。

[控件初始化](src/windows/controls.cpp) 将两侧的 `shrinkPriority` 设为 1。拖窄主窗时，素材库和属性区先收缩，中央波形和选区按钮最后让出空间。切换专注模式可直接隐藏两侧。

### 第二轮 · 只看选区变化

在 [controls.cpp](src/windows/controls.cpp) 里沿 `body → timeline → range → presets → last` 找“后半段”。从 `editRange` 跟到 `refresh`。同一组控件随素材选择重新指向成员数组里的设置。每次编辑提高版本号，并清除过期读数。

### 第三轮 · 只看一次任务

从 [jobs.cpp](src/windows/jobs.cpp) 的 `start` 进入 [analyser.cppm](src/domain/analyser.cppm)。线程按值取得工单和两个发送端，选区按 100 块计算。进度允许跳过，终态有限次重试。若队列一直拒绝终态，终端会记录任务号，可按取消恢复操作。曲线和计算共用 [signal.cppm](src/domain/signal.cppm) 的信号定义，采样点数不同。

| 判断 | 业务意义 | 处理 |
|---|---|---|
| 任务号与 active 不同 | 已经取消或已换任务 | 丢弃该消息 |
| 任务号一致，版本不同 | 用户已改动正在分析的设置 | 只送历史，保留当前编辑状态 |
| 两者一致 | 结果仍适用于面板 | 更新检测值并送历史 |

### 第四轮 · 跟踪两扇窗之间的消息

[入口](src/main.cpp) 持有窗口，关系列在下面。两扇窗口通过 [消息定义](src/domain/messages.cppm) 通信，没有任何一扇窗口导入另一扇窗口的业务类型。

~~~text
Studio ──ShowHistory / Result────→ History
Studio ←─Recall（仅用户点击时）── History
Studio ←─Progress / Result──────── 分析线程
~~~

[History](src/windows/history.cppm) 隐藏时仍接收分析结果。只在点击恢复时发回参数，收到新记录不会自动要求主窗恢复。业务层既不会互相拥有，也不会形成消息回路。

## 观察与排查

1. 打开历史，空列表时恢复按钮不可用。分析旁白后，核对历史里的素材、区间、增益和峰值。
2. 分析中改变选区，结束后主窗保持“尚未分析”，历史中出现原选区的结果。
3. 启动、立即取消，再启动。上一任务的进度和终态都不应覆盖当前任务。
4. 在历史里选一条记录，改动工作台后恢复设置。恢复只复制参数，再次分析才产生新结果。
5. 隐藏历史后继续分析，再次显示时应有新记录。分析中关闭主窗口，后台收到停止请求。

## 动手改一处

先只在 ui/timeline/range.cppm 增加“中间一半”，再在 controls.cpp 绑定 editRange(.25f, .75f)。其余九个布局文件无需修改。

## 文件入口

[main.cpp](src/main.cpp) · [ui/toolbar.cppm](src/ui/toolbar.cppm) · [ui/library.cppm](src/ui/library.cppm) · [ui/timeline/scope.cppm](src/ui/timeline/scope.cppm) · [ui/timeline/range.cppm](src/ui/timeline/range.cppm) · [ui/timeline/root.cppm](src/ui/timeline/root.cppm) · [ui/inspector.cppm](src/ui/inspector.cppm) · [ui/body.cppm](src/ui/body.cppm) · [ui/footer.cppm](src/ui/footer.cppm) · [ui/history.cppm](src/ui/history.cppm) · [ui/root.cppm](src/ui/root.cppm) · [domain/messages.cppm](src/domain/messages.cppm) · [domain/signal.cppm](src/domain/signal.cppm) · [domain/analyser.cppm](src/domain/analyser.cppm) · [windows/studio.cppm](src/windows/studio.cppm) · [windows/controls.cpp](src/windows/controls.cpp) · [windows/jobs.cpp](src/windows/jobs.cpp) · [windows/history.cppm](src/windows/history.cppm)

单独目标为 `lesson63`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 五万次进度更新只排一个待处理通知](../lesson62_progress_mailbox/README.md)
