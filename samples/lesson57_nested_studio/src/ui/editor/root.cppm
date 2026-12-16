export module edit.editor;
import std;
import mkui;
import edit.wave;
import edit.transport;

export namespace EditCenter {
    auto layout() {
        using namespace Mk::ui;
        return column("editor"_id).margin(0).spacing(14).children(
            WaveUI::layout(), TransportUI::layout());
    }
}
