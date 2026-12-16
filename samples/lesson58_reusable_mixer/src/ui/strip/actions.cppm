export module mixer.actions;
import std;
import mkui;

export namespace StripActions {
    auto layout() {
        using namespace Mk::ui;
        return row("actions"_id).margin(0).spacing(8).children(
            button("mute"_id, "静音"), button("reset"_id, "复位"));
    }
}
