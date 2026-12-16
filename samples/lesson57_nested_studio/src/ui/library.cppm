export module edit.library;
import std;
import mkui;

export namespace EditLibrary {
    auto layout() {
        using namespace Mk::ui;
        return column("library"_id).margin(0).spacing(10).children(
            label("caption"_id, "素材库"),
            button("voice"_id, "01   旁白"),
            button("room"_id, "02   环境声"),
            button("music"_id, "03   配乐"));
    }
}
