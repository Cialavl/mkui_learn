module desk.studio;
import std;
import mkui;
import desk.ui;
import desk.messages;
import desk.signal;

using namespace Mk::ui;

void Studio::init() {
    auto& bar = window["toolbar"_id];
    auto& body = window["body"_id];
    auto& library = body["library"_id];
    auto& timeline = body["timeline"_id];
    auto& inspector = body["inspector"_id];
    auto& range = timeline["range"_id];
    setStretch(bar["gap"_id], 1);
    setStretch(body, 1);
    // 侧栏先让出空间，保留中间选区按钮的操作宽度。
    setSizeOverrides(library, {.minWEm = 7, .prefWEm = 10, .shrinkPriority = 1});
    setSizeOverrides(timeline, {.minWEm = 13, .prefWEm = 22});
    setStretch(timeline, 1);
    setSizeOverrides(inspector, {.minWEm = 9, .prefWEm = 12, .shrinkPriority = 1});
    library["hint"_id].text = "选区和增益按素材保存。\n分析时可继续编辑。";
    library["voice"_id].onClick([this] { choose(0); });
    library["street"_id].onClick([this] { choose(1); });
    library["band"_id].onClick([this] { choose(2); });

    auto& plot = timeline["scope"_id].child["signal"_id];
    plot.values = &waveform;
    plot.size = {0, 188};
    plot.scaleMin = -2.4f;
    plot.scaleMax = 2.4f;
    inspector["gain"_id].name = "增益";
    inspector["gain"_id].mx = 2.f;
    inspector["gain"_id].onChange = [this](const float&) { refresh(); };
    range["start"_id].name = "起点";
    range["end"_id].name = "终点";
    range["start"_id].onChange = [this](const float& start) {
        const auto end = clips[selected].end;
        editRange(std::min(start, end - .01f), end);
    };
    range["end"_id].onChange = [this](const float& end) {
        const auto start = clips[selected].start;
        editRange(start, std::max(end, start + .01f));
    };
    auto& presets = range["presets"_id];
    presets["first"_id].onClick([this] { editRange(0, .5f); });
    presets["all"_id].onClick([this] { editRange(0, 1); });
    presets["last"_id].onClick([this] { editRange(.5f, 1); });

    bar["focus"_id].onClick([this] {
        focusMode = !focusMode;
        auto& middle = window["body"_id];
        setVisible(middle["library"_id], !focusMode);
        setVisible(middle["inspector"_id], !focusMode);
        window["toolbar"_id]["focus"_id].label = focusMode ? "显示两侧" : "专注模式";
    });
    bar["history"_id].onClick([this] {
        if (!openHistory.post(Audit::ShowHistory{})) status("历史窗暂不可用");
    });
    bar["reset"_id].onClick([this] {
        clips[selected] = Audit::Settings{selected};
        choose(selected);
    });
    auto& buttons = window["footer"_id]["commands"_id];
    buttons["analyse"_id].onClick([this] { start(); });
    buttons["cancel"_id].onClick([this] {
        worker.request_stop();
        active = 0;
        setBusy(false);
        window["footer"_id]["progress"_id].value = 0.f;
        status("已取消，忽略这次任务的迟到结果");
    });
    window.onClosing([this] { worker.request_stop(); });
    setBusy(false);
    choose(0);
}

void Studio::choose(int index) {
    selected = index;
    auto& settings = clips[index];
    auto& body = window["body"_id];
    auto& range = body["timeline"_id]["range"_id];
    range["start"_id].value = &settings.start;
    range["end"_id].value = &settings.end;
    body["inspector"_id]["gain"_id].value = &settings.gain;
    refresh();
}

void Studio::editRange(float first, float last) {
    auto& s = clips[selected];
    s.start = std::clamp(first, 0.f, .99f);
    s.end = std::clamp(last, s.start + .01f, 1.f);
    refresh();
}

void Studio::refresh() {
    ++revision;
    const auto& s = clips[selected];
    for (int i = 0; i < int(waveform.size()); ++i)
        waveform[i] = Audit::selectedSample(s, double(i) / (waveform.size() - 1));
    auto& body = window["body"_id];
    auto& plot = body["timeline"_id]["scope"_id].child;
    plot["heading"_id].text = std::format("{}   /   选区预览", Audit::names[selected]);
    plot["range"_id].text = std::format("{:.0f}% 到 {:.0f}%     版本 {}",
        s.start * 100, s.end * 100, revision);
    auto& info = body["inspector"_id];
    info["gainValue"_id].text = std::format("增益 {:.2f}", s.gain);
    info["peak"_id].text = "峰值  —";
    info["rms"_id].text = "均方根  —";
    info["level"_id].value = 0.f;
    info["verdict"_id].text = "当前设置尚未分析";
    if (!active) {
        window["footer"_id]["progress"_id].value = 0.f;
        status("就绪");
    }
    window.requestFrame();
}
