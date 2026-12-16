export module mixer.strip;
import std;
import mkui;
import mixer.model;
import mixer.strip.layout;

export struct Strip {
    Mk::View<Strip> ui;
    auto layout() { return StripUI::layout(); }

    void refresh(const Channel& channel) {
        using namespace Mk::ui;
        auto& meter = ui["meter"_id];
        meter["readout"_id].text = std::format("输出 {:.0f}%", channel.effective() * 100);
        meter["level"_id].value = channel.effective();
        ui["actions"_id]["mute"_id].label = channel.muted ? "取消静音" : "静音";
    }

    void connect(Channel& channel, std::function<void()>& changed) {
        using namespace Mk::ui;
        ui["title"_id].text = channel.title;
        auto& fader = ui["meter"_id]["fader"_id];
        fader.name = "推子";
        fader.value = &channel.gain;
        fader.onChange = [&changed](const float&) { changed(); };
        auto& actions = ui["actions"_id];
        actions["mute"_id].onClick([&channel, &changed] {
            channel.muted = !channel.muted;
            changed();
        });
        actions["reset"_id].onClick([&channel, &changed] {
            channel.gain = .75f;
            channel.muted = false;
            changed();
        });
    }
};
