export module desk.ui:history;
import std;
import mkui;

export namespace DeskUI {
    auto history() {
        using namespace Mk::ui;
        return column("history"_id).margin(16).spacing(10).children(
            label("caption"_id, "选择一条记录可还原当时的参数"),
            virtualList("records"_id),
            label("status"_id, "尚无已完成的分析"),
            row("actions"_id).margin(0).children(
                button("recall"_id, "恢复所选设置"), button("hide"_id, "隐藏历史")));
    }
}
