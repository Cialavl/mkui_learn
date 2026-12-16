export module edit.ui;
import std;
import mkui;
import edit.toolbar;
import edit.body;
import edit.footer;

export namespace EditorUI {
    auto layout() {
        using namespace Mk::ui;
        return column("root"_id).margin(18).spacing(14).children(
            EditToolbar::layout(), EditBody::layout(), EditFooter::layout());
    }
}
