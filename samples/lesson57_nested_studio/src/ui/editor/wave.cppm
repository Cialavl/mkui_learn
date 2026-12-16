export module edit.wave;
import std;
import mkui;

export namespace WaveUI {
    auto layout() {
        using namespace Mk::ui;
        return card("scope"_id).margin(0).padding(12).child(
            column("plotArea"_id).margin(0).spacing(8).children(
                label("title"_id, "波形"), plotLines("signal"_id), label("peak"_id, "")));
    }
}
