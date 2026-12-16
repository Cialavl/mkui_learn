export module edit.body;
import std;
import mkui;
import edit.library;
import edit.editor;
import edit.inspector;

export namespace EditBody {
    auto layout() {
        using namespace Mk::ui;
        return row("body"_id).margin(0).spacing(16).children(
            EditLibrary::layout(), EditCenter::layout(), EditInspector::layout());
    }
}
