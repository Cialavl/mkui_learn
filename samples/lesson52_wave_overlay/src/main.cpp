import std;
import mkui;
using namespace Mk::ui;

struct WaveMeter {
    static constexpr auto title = "52  /  峰值监看";
    Mk::View<WaveMeter> window;
    float gain = 0.8f;
    std::vector<float> samples = std::vector<float>(512);

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("heading"_id, "峰值超过 1 的部分将被裁剪"),
            overlay("scope"_id).margin(0).children(
                plotLines("signal"_id), offset("badge"_id, label("peak"_id, ""))),
            sliderF("gain"_id), progressBar("level"_id), button("reset"_id, "恢复默认增益"));
    }

    void recalculate() {
        float peak = 0;
        int clipped{};
        for (int i = 0; i < int(samples.size()); ++i) {
            const float sample = gain * std::sin(i * 0.17f) * (0.65f + 0.35f * std::sin(i * 0.05f));
            peak = std::max(peak, std::abs(sample));
            if (std::abs(sample) > 1) ++clipped;
            samples[i] = std::clamp(sample, -1.f, 1.f);
        }
        auto& peakLabel = window["scope"_id]["badge"_id].child;
        peakLabel.text = std::format("峰值 {:.2f}    削波 {} 点", peak, clipped);
        window["level"_id].value = std::min(peak, 1.f);
        window.requestFrame();
    }

    void init() {
        auto& scope = window["scope"_id];
        auto& plot = scope["signal"_id];
        plot.values = &samples;
        plot.scaleMin = -1.3f;
        plot.scaleMax = 1.3f;
        plot.size = {0, 210};
        scope["badge"_id].dxEm = 0.8f;
        scope["badge"_id].dyEm = 0.5f;
        auto& slider = window["gain"_id];
        slider.name = "增益";
        slider.value = &gain;
        slider.mx = 2.f;
        slider.onChange = [this](const float&) { recalculate(); };
        window["reset"_id].onClick([this] { gain = 0.8f; recalculate(); });
        recalculate();
    }
};

int main() {
    Mk::Window<WaveMeter> app(Mk::Floating{}.size(870, 440));
    app.show();
    return Mk::engine().run();
}
