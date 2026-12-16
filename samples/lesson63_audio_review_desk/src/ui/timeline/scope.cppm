export module desk.ui:scope;
import std;
import mkui;

export namespace DeskUI {
    auto scope() {
        using namespace Mk::ui;
        return card("scope"_id).margin(0).padding(14).child(
            column("inside"_id).margin(0).spacing(10).children(
                label("heading"_id, "当前波形"),
                plotLines("signal"_id),
                label("range"_id, "分析区间")));
    }
}
