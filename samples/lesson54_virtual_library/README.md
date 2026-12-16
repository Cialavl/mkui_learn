# 54　一万条素材与详情联动

用稳定素材编号保留选择，在过滤和逆序后定位到同一条记录。拖窄时，详情移到列表下方。

## 结构

~~~text
tools → ids 过滤与排序 → rowKeys / rowCount
                           ↓
body     [可见行的文本]  [选中编号、时长、当前行]
         row → ids[row] → selected
~~~

## 阅读顺序

1. `ids` 只保存整数。列表通过 `text(row)` 在需要时生成显示文字。
2. `rowKeys` 和 `selected` 使用素材编号，`onSelect` 和 `scrollTo` 使用当前行号。过滤或排序后重新映射。
3. `BrowserPanes` 通过 `visitChildren` 挂载列表和详情。`responsiveSplit` 在可用宽度达到 `26 × 字号 + 16` 像素时左右分栏，否则上下排列。`hintOf` 提供详情区所需高度。拖动窗口只改绘制矩形。
4. 一万条数据只有一个列表控件。`describe` 的线性查找只在选择或重排时发生。

## 观察与排查

1. 选第 7 条再逆序，详情应保持 00007，当前行改变。
2. 只看已标记时有 1428 条。保持逆序拖窄窗口，点击“定位已选素材”，编号 00007 应在最后一行，详情位于列表下方。
3. 切回全部，选择一条未标记记录再过滤，详情区会说明它已被隐藏。

## 动手改一处

用 ID 到行号的反向表替换 `find`，将查找开销移到重排时。

## 文件入口

[main.cpp](src/main.cpp)

单独目标为 `lesson54`。打开[课程目录](../../README.md)查看前置知识和同组样例。

[上一课 · 宽屏三栏与窄屏专注模式](../lesson53_adaptive_inspector/README.md)　|　[下一课 · 可浮动的四区工作台](../lesson55_dock_workspace/README.md)
