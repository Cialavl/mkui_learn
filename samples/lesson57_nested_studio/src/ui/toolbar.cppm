export module edit.toolbar;
import std;
import mkui;

export namespace EditToolbar {
    auto layout() {
        using namespace Mk::ui;
        return row("toolbar"_id).margin(0).spacing(10).children(
            label("project"_id, "剪辑室   /   Morning"),
            spacer("gap"_id), button("focus"_id, "专注模式"), button("reset"_id, "重置"));
    }
}
