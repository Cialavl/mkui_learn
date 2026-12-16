import std;
import mkui;
using namespace Mk::ui;

auto detailFields() {
    return column("info"_id).margin(0).spacing(8).children(
        label("title"_id, "素材详情"), label("name"_id, "未选择"), plotLines("wave"_id),
        label("duration"_id, ""), label("position"_id, ""), spacer("tail"_id));
}

struct BrowserPanes {
    ChromeSlot chromeSlot{};
    VirtualList<"list"> list;
    decltype(part(detailFields())) info{detailFields()};
    LayoutCandidate full, compact, minimum, textOnly;

    void visitChildren(auto visit) { visit(list); visit(info); }

    Size hint(const Size& available) const {
        return {available.w, 12 * metrics::fontSize()};
    }

    void prepareDetails() {
        auto& wave = info["wave"_id];
        setSizeOverrides(wave, {.minHEm = 2, .maxHEm = 9, .shrinkPriority = 1});
        setStretch(wave, 3);
        setStretch(info["tail"_id], 1);
        // 每档都写明会变化的首选高度，避免从紧凑档返回时继续使用 4 em。
        full.updateSizeOverrides(wave, [](auto& s) { s.prefHEm = 6; });
        full.setVisible(info["title"_id], true);
        full.setVisible(wave, true);
        full.setLength(info.spacing, 8);

        compact = full;
        compact.setVisible(info["title"_id], false);
        compact.setLength(info.spacing, 4);
        compact.updateSizeOverrides(wave, [](auto& s) { s.prefHEm = 4; });
        minimum = compact;
        minimum.updateSizeOverrides(wave, [](auto& s) { s.fixedHEm = s.minHEm; });
        textOnly = compact;
        textOnly.setVisible(wave, false);
    }

    void draw(const Rect& bounds) {
        const float em = metrics::fontSize();
        // 只用纯文字档确定下限，避免上一帧的波形高度影响这次分栏。
        const auto split = responsiveSplit(bounds, list, info, {
            .gap = 16, .firstFraction = .65f, .firstStackedFraction = .6f,
            .firstMinimum = {15 * em, 4 * em},
            .secondMinimum = {11 * em, textOnly.measureAtWidth(info, bounds.w).h}});
        const auto fits = [&](const LayoutCandidate& plan) {
            return plan.measureAtWidth(info, split.second.w).h <= split.second.h;
        };
        // 下限只用于试排，紧凑档仍允许波形利用剩余高度。
        if (fits(full)) full.apply();
        else if (fits(minimum)) compact.apply();
        else textOnly.apply();
        Mk::wg2::layout(list, split.first);
        Mk::wg2::layout(info, split.second);
    }
};

struct Library {
    static constexpr auto title = "54  /  素材库";
    Mk::View<Library> window;
    std::vector<int> ids;
    int selected = 1;
    std::vector<float> samples = std::vector<float>(256);
    bool onlyMarked{};
    bool reversed{};

    auto layout() {
        return column("root"_id).margin(16).spacing(12).children(
            wrap("tools"_id,
                button("filter"_id, "全部 / 已标记"), button("sort"_id, "切换顺序"),
                button("locate"_id, "定位已选素材")),
            customWidget("body"_id, [] { return BrowserPanes{}; }),
            label("status"_id, ""));
    }

    void describe(bool scroll) {
        auto& body = window["body"_id];
        auto& info = body.info;
        // 只给当前素材生成示意波形，不读取音频文件。
        for (int i = 0; i < int(samples.size()); ++i) {
            const float t = float(i) / samples.size();
            samples[i] = std::sin(t * (70 + selected % 31)) * std::cos(t * (6 + selected % 13));
        }
        info["name"_id].text = std::format("录音 {:05}.wav", selected);
        info["duration"_id].text = std::format("时长 {} 秒", 2 + selected % 90);
        const auto it = std::ranges::find(ids, selected);
        if (it == ids.end()) {
            info["position"_id].text = "已被过滤，仍保留选择";
            return;
        }
        const int row = int(it - ids.begin());
        info["position"_id].text = std::format("当前第 {} 行", row + 1);
        if (scroll) body.list.scrollTo = row;
    }

    void rebuild() {
        ids.clear();
        for (int id = 1; id <= 10000; ++id)
            if (!onlyMarked || id % 7 == 0) ids.push_back(id);
        if (reversed) std::ranges::reverse(ids);
        auto& list = window["body"_id].list;
        list.rowKeys = ids;
        list.rowCount = int(ids.size());
        window["status"_id].text = std::format("{} 条    {}    {}", ids.size(),
            onlyMarked ? "仅已标记" : "全部", reversed ? "逆序" : "正序");
        describe(true);
    }

    void init() {
        window.host().setScalePolicy({});
        auto& body = window["body"_id];
        auto& list = body.list;
        auto& wave = body.info["wave"_id];
        wave.values = &samples;
        wave.scaleMin = -1.f;
        wave.scaleMax = 1.f;
        body.prepareDetails();
        setStretch(body, 1);
        list.selected = &selected;
        list.text = [this](int row) {
            int id = ids.at(row);
            return std::format("{:05}    录音片段    {}", id, id % 7 == 0 ? "已标记" : "");
        };
        list.onSelect = [this](int row) { selected = ids.at(row); describe(false); };
        auto& tools = window["tools"_id];
        tools["filter"_id].onClick([this] { onlyMarked = !onlyMarked; rebuild(); });
        tools["sort"_id].onClick([this] { reversed = !reversed; rebuild(); });
        tools["locate"_id].onClick([this] { describe(true); });
        rebuild();
    }
};

int main() {
    Mk::Window<Library> app(Mk::Floating{}.size(1020, 680).minimumClientSize({420, 490}));
    app.show();
    return Mk::engine().run();
}
