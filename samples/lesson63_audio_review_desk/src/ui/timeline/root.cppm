export module desk.ui:timeline;
import std;
import mkui;
export import :scope;
export import :range;

export namespace DeskUI {
    auto timeline() {
        using namespace Mk::ui;
        return column("timeline"_id).margin(0).spacing(12).children(
            scope(), selection());
    }
}
