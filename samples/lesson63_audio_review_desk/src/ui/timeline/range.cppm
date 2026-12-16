export module desk.ui:range;
import std;
import mkui;

export namespace DeskUI {
    auto selection() {
        using namespace Mk::ui;
        return column("range"_id).margin(0).spacing(8).children(
            sliderF("start"_id), sliderF("end"_id),
            row("presets"_id).margin(0).spacing(8).children(
                button("first"_id, "前半段"), button("all"_id, "整段"),
                button("last"_id, "后半段")));
    }
}
