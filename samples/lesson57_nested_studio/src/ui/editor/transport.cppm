export module edit.transport;
import std;
import mkui;

export namespace TransportUI {
    auto layout() {
        using namespace Mk::ui;
        return column("transport"_id).margin(0).spacing(8).children(
            progressBar("position"_id),
            row("keys"_id).margin(0).children(
                button("prev"_id, "上一秒"), button("home"_id, "回起点"),
                button("next"_id, "下一秒")));
    }
}
