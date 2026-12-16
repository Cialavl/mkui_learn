export module desk.ui:inspector;
import std;
import mkui;

export namespace DeskUI {
    auto inspector() {
        using namespace Mk::ui;
        return column("inspector"_id).margin(0).spacing(12).children(
            label("heading"_id, "属性与检测"),
            sliderF("gain"_id), label("gainValue"_id, ""),
            separator("divide"_id), label("peak"_id, "峰值  —"),
            label("rms"_id, "均方根  —"), progressBar("level"_id),
            textWrapped("verdict"_id));
    }
}
