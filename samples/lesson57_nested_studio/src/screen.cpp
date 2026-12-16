module edit.screen;
import std;
import mkui;
import edit.ui;

using namespace Mk::ui;

void ClipEditor::init() {
    auto& body = window["body"_id];
    auto& library = body["library"_id];
    auto& editor = body["editor"_id];
    auto& inspector = body["inspector"_id];
    setStretch(window["toolbar"_id]["gap"_id], 1);
    setStretch(body, 1);
    setSizeOverrides(library, {.fixedW = 178});
    setStretch(editor, 1);
    setSizeOverrides(inspector, {.fixedW = 236});
    auto& plot = editor["scope"_id].child["signal"_id];
    plot.values = &samples;
    plot.size = {0, 218};
    plot.scaleMin = -1.6f;
    plot.scaleMax = 1.6f;
    auto& slider = inspector["gain"_id];
    slider.name = "增益";
    slider.mx = 1.5f;
    slider.onChange = [this](const float&) { redraw(); };
    inspector["normal"_id].onClick([this] { clips[current].gain = 1; redraw(); });
    library["voice"_id].onClick([this] { choose(0); });
    library["room"_id].onClick([this] { choose(1); });
    library["music"_id].onClick([this] { choose(2); });
    auto& keys = editor["transport"_id]["keys"_id];
    keys["prev"_id].onClick([this] { seek(-1); });
    keys["next"_id].onClick([this] { seek(1); });
    keys["home"_id].onClick([this] { clips[current].cursor = 0; redraw(); });
    window["toolbar"_id]["focus"_id].onClick([this] { focus(!focused); });
    window["toolbar"_id]["reset"_id].onClick([this] {
        for (auto& clip : clips) { clip.cursor = 0; clip.gain = 1; }
        focus(false);
        choose(0);
    });
    choose(0);
}

void ClipEditor::focus(bool enabled) {
    focused = enabled;
    setVisible(window["body"_id]["library"_id], !focused);
    setVisible(window["body"_id]["inspector"_id], !focused);
    window["toolbar"_id]["focus"_id].label = focused ? "显示两侧" : "专注模式";
}

void ClipEditor::choose(int id) {
    current = id;
    // clips 是固定长度的成员数组，滑块始终指向其中一个稳定的字段。
    window["body"_id]["inspector"_id]["gain"_id].value = &clips[id].gain;
    redraw();
}

void ClipEditor::seek(int seconds) {
    auto& clip = clips[current];
    clip.cursor = std::clamp(clip.cursor + seconds, 0, clip.seconds);
    redraw();
}

void ClipEditor::redraw() {
    const auto& clip = clips[current];
    float peak{};
    for (int i = 0; i < int(samples.size()); ++i) {
        const float t = float(i) + 31.f * clip.cursor;
        samples[i] = clip.gain * std::sin(t * clip.frequency) * std::cos(t * .019f);
        peak = std::max(peak, std::abs(samples[i]));
    }
    auto& body = window["body"_id];
    auto& editor = body["editor"_id];
    auto& scope = editor["scope"_id].child;
    scope["title"_id].text = clip.name + "   /   局部波形";
    scope["peak"_id].text = std::format("当前峰值 {:.2f}", peak);
    editor["transport"_id]["position"_id].value = float(clip.cursor) / clip.seconds;
    auto& inspector = body["inspector"_id];
    inspector["duration"_id].text = std::format("素材长度 {} 秒", clip.seconds);
    inspector["level"_id].text = std::format("增益 {:.2f}", clip.gain);
    auto& footer = window["footer"_id];
    footer["clip"_id].text = clip.name;
    footer["clock"_id].text = std::format("{:02} / {:02} 秒", clip.cursor, clip.seconds);
    footer["warning"_id].text = peak > 1 ? "峰值超限" : "电平正常";
    window.requestFrame();
}
