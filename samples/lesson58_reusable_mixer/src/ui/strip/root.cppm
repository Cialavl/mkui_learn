export module mixer.strip.layout;
import std;
import mkui;
import mixer.meter;
import mixer.actions;

export namespace StripUI {
    auto layout() {
        using namespace Mk::ui;
        return column("strip"_id).margin(14).spacing(14).children(
            label("title"_id, "声道"), MeterUI::layout(), StripActions::layout());
    }
}
