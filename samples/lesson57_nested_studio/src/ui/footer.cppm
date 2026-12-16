export module edit.footer;
import std;
import mkui;

export namespace EditFooter {
    auto layout() {
        using namespace Mk::ui;
        return row("footer"_id).margin(0).children(
            label("clip"_id, ""), label("clock"_id, ""), label("warning"_id, ""));
    }
}
