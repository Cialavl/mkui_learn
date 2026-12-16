export module setup.screen;
import std;
import mkui;
import setup.ui;

export struct RecordingSetup {
    static constexpr auto title = "56  /  录制设置";
    Mk::View<RecordingSetup> window;
    std::string source = "麦克风";
    int rate = 48000;
    int channels = 1;
    auto layout() { return SetupUI::layout(); }

    void refresh() {
        using namespace Mk::ui;
        auto& report = window["summary"_id].child;
        report["result"_id].text = std::format("{}   /   {} Hz   /   {} 声道", source, rate, channels);
        const double mib = double(rate) * channels * 2 * 60 / (1024 * 1024);
        report["bytes"_id].text = std::format("16 位 PCM 每分钟约 {:.2f} MiB", mib);
    }

    void init() {
        using namespace Mk::ui;
        auto& device = window["source"_id]["device"_id];
        auto& format = window["format"_id];
        device["mic"_id].onClick([this] { source = "麦克风"; refresh(); });
        device["line"_id].onClick([this] { source = "线路输入"; refresh(); });
        format["rates"_id]["voice"_id].onClick([this] { rate = 24000; refresh(); });
        format["rates"_id]["studio"_id].onClick([this] { rate = 48000; refresh(); });
        format["channels"_id]["one"_id].onClick([this] { channels = 1; refresh(); });
        format["channels"_id]["two"_id].onClick([this] { channels = 2; refresh(); });
        window["summary"_id].child["reset"_id].onClick([this] {
            source = "麦克风";
            rate = 48000;
            channels = 1;
            refresh();
        });
        refresh();
    }
};
