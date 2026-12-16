export module setup.source;
import std;
import mkui;

export namespace SourceUI {
    auto layout() {
        using namespace Mk::ui;
        return column("source"_id).margin(0).spacing(8).children(
            label("caption"_id, "01   输入设备"),
            row("device"_id).margin(0).children(
                button("mic"_id, "麦克风"), button("line"_id, "线路输入")));
    }
}
