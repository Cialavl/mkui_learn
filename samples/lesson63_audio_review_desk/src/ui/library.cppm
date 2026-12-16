export module desk.ui:library;
import std;
import mkui;

export namespace DeskUI {
    auto library() {
        using namespace Mk::ui;
        return column("library"_id).margin(0).spacing(12).children(
            label("heading"_id, "素材   /   03"),
            button("voice"_id, "01   清晨旁白"),
            button("street"_id, "02   城市环境"),
            button("band"_id, "03   乐队片段"),
            separator("line"_id),
            textWrapped("hint"_id));
    }
}
