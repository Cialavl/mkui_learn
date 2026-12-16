export module mixer.screen;
import std;
import mkui;
import mixer.model;
import mixer.ui;

export struct Mixer {
    static constexpr auto title = "58  /  三路混音";
    std::array<Channel, 3> channels{{{"人声"}, {"钢琴"}, {"鼓组"}}};
    std::function<void()> changed = [this] { refresh(); };
    Mk::View<Mixer> window;
    auto layout() { return MixerUI::layout(channels, changed); }

    void init() {
        using namespace Mk::ui;
        window["master"_id]["reset"_id].onClick([this] {
            for (auto& channel : channels) {
                channel.gain = .75f;
                channel.muted = false;
            }
            refresh();
        });
        refresh();
    }

    void refresh() {
        using namespace Mk::ui;
        auto& row = window["strips"_id];
        row["voice"_id].refresh(channels[0]);
        row["piano"_id].refresh(channels[1]);
        row["drums"_id].refresh(channels[2]);
        float sum{};
        for (const auto& channel : channels) sum += channel.effective();
        const float average = sum / float(channels.size());
        auto& master = window["master"_id];
        master["sum"_id].value = average;
        master["level"_id].text = std::format("三路平均输出  {:.0f}%", average * 100);
    }
};
