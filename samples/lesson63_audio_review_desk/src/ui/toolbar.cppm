export module desk.ui:toolbar;
import std;
import mkui;

export namespace DeskUI {
    auto toolbar() {
        using namespace Mk::ui;
        return row("toolbar"_id).margin(0).spacing(10).children(
            label("heading"_id, "声音审校室"),
            spacer("gap"_id),
            button("focus"_id, "专注模式"),
            button("history"_id, "分析历史"),
            button("reset"_id, "重置当前素材"));
    }
}
