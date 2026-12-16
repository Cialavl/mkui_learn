export module setup.format;
import std;
import mkui;

export namespace FormatUI {
    auto layout() {
        using namespace Mk::ui;
        return column("format"_id).margin(0).spacing(8).children(
            label("caption"_id, "02   录制格式"),
            row("rates"_id).margin(0).children(
                button("voice"_id, "24 kHz"), button("studio"_id, "48 kHz")),
            row("channels"_id).margin(0).children(
                button("one"_id, "单声道"), button("two"_id, "立体声")));
    }
}
