export module mixer.meter;
import std;
import mkui;

export namespace MeterUI {
    auto layout() {
        using namespace Mk::ui;
        return column("meter"_id).margin(0).spacing(8).children(
            label("readout"_id, ""), progressBar("level"_id), sliderF("fader"_id));
    }
}
