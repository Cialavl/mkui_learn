export module desk.ui;
import std;
import mkui;
export import :toolbar;
export import :body;
export import :footer;
export import :history;

export namespace DeskUI {
    auto workspace() {
        using namespace Mk::ui;
        return column("root"_id).margin(18).spacing(14).children(
            toolbar(), body(), footer());
    }
}
