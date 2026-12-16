export module mixer.ui;
import std;
import mkui;
import mixer.strip;
import mixer.model;
import mixer.master;

export namespace MixerUI {
    auto layout(std::array<Channel, 3>& channels, std::function<void()>& changed) {
        using namespace Mk::ui;
        return column("root"_id).margin(18).spacing(14).children(
            label("title"_id, "三路混音   /   每路单独控制"),
            row("strips"_id).margin(0).spacing(10).children(
                component("voice"_id, Strip{}).connect(channels[0], changed),
                component("piano"_id, Strip{}).connect(channels[1], changed),
                component("drums"_id, Strip{}).connect(channels[2], changed)),
            separator("line"_id), MasterUI::layout());
    }
}
