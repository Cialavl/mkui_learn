import std;
import mkui;
using namespace Mk::ui;

struct PadBank {
    static constexpr auto title = "50  /  素材墙";
    Mk::View<PadBank> window;
    std::array<int, 6> hits{};
    static constexpr float margin = 18, gap = 10, spacing = 12;
    static constexpr float cellEm = 11, rowsEm = 12;
    int columns{};

    auto layout() {
        return column("root"_id).margin(margin).spacing(spacing).children(
            label("mode"_id, ""),
            grid("pads"_id,
                button("kick"_id, "底鼓"), button("snare"_id, "军鼓"),
                button("hat"_id, "踩镲"), button("bass"_id, "贝斯"),
                button("piano"_id, "钢琴"), button("vocal"_id, "人声")),
            label("recent"_id, "点击素材统计次数"));
    }

    void arrange() {
        const float width = metrics::availRegion().x - 2 * margin;
        const float em = metrics::fontSize();
        const int next = std::clamp(int((width + gap) / (cellEm * em + gap)), 1, 3);
        // 单列时行间距最多。客户区还要容纳两行文字、根布局边距和窗口内边距。
        const auto padding = metrics::windowPadding();
        const Mk::ClientPixels minimum{
            int(std::ceil(cellEm * em + 2 * (margin + padding.x))),
            int(std::ceil((rowsEm + 2) * em + (hits.size() - 1) * gap
                          + 2 * (margin + spacing + padding.y)))};
        if (window.host().minimumClientSize() != minimum)
            window.host().setMinimumClientSize(minimum);
        if (next == columns) return;
        columns = next;
        auto& pads = window["pads"_id];
        pads.cols = columns;
        const int rows = (int(hits.size()) + columns - 1) / columns;
        const SizeOverrides cell{.minWEm = cellEm, .fixedHEm = rowsEm / rows};
        std::apply([&](auto&... pad) { (setSizeOverrides(pad, cell), ...); }, pads.children);
        window["mode"_id].text = std::format("当前 {} 列  ·  列宽 ≥ {} em", columns, int(cellEm));
    }

    void init() {
        window.host().setScalePolicy({});
        auto& pads = window["pads"_id];
        pads.marginX = 0;
        pads.marginY = 0;
        pads.spacing = gap;
        setStretch(pads, 1);
        auto wire = [this](auto& pad, int index, std::string name) {
            pad.onClick([this, index, name] {
                window["recent"_id].text = std::format("{}  ·  第 {} 次", name, ++hits[index]);
            });
        };
        wire(pads["kick"_id], 0, "底鼓");
        wire(pads["snare"_id], 1, "军鼓");
        wire(pads["hat"_id], 2, "踩镲");
        wire(pads["bass"_id], 3, "贝斯");
        wire(pads["piano"_id], 4, "钢琴");
        wire(pads["vocal"_id], 5, "人声");
        window.onFrame([this] { arrange(); });
    }
};

int main() {
    Mk::Window<PadBank> app(Mk::Floating{}.size(940, 520));
    app.show();
    return Mk::engine().run();
}
