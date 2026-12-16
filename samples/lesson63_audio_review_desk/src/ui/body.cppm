export module desk.ui:body;
import std;
import mkui;
export import :library;
export import :timeline;
export import :inspector;

export namespace DeskUI {
    auto body() {
        using namespace Mk::ui;
        return row("body"_id).margin(0).spacing(16).children(
            library(), timeline(), inspector());
    }
}
