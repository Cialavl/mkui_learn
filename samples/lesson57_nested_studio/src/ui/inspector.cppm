export module edit.inspector;
import std;
import mkui;

export namespace EditInspector {
    auto layout() {
        using namespace Mk::ui;
        return column("inspector"_id).margin(0).spacing(10).children(
            label("caption"_id, "当前素材"),
            label("duration"_id, ""), sliderF("gain"_id),
            label("level"_id, ""), button("normal"_id, "单位增益"));
    }
}
