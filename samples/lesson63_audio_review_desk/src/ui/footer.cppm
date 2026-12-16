export module desk.ui:footer;
import std;
import mkui;

export namespace DeskUI {
    auto footer() {
        using namespace Mk::ui;
        return column("footer"_id).margin(0).spacing(8).children(
            separator("line"_id),
            row("commands"_id).margin(0).spacing(12).children(
                button("analyse"_id, "分析选区"), button("cancel"_id, "取消任务"),
                label("state"_id, "就绪")),
            progressBar("progress"_id));
    }
}
