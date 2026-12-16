import std;
import mkui;
using namespace Mk::ui;

auto detailFields() {
    return column("info"_id).margin(0).spacing(8).children(
        label("title"_id, "素材详情"), label("name"_id, "未选择"),
        label("duration"_id, ""), label("position"_id, ""));
}

struct BrowserPanes {
    ChromeSlot chromeSlot{};
    VirtualList<"list"> list;
    decltype(part(detailFields())) info{detailFields()};

    void visitChildren(auto visit) { visit(list); visit(info); }

    Size hint(const Size& available) const {
        return {available.w, 12 * metrics::fontSize()};
    }

    void draw(const Rect& bounds) {
        const float em = metrics::fontSize();
        // 分栏只改变两个矩形。列表和详情始终保持挂载。
        const auto split = responsiveSplit(bounds, list, info, {
            .gap = 16, .firstFraction = .65f, .firstStackedFraction = .6f,
            .firstMinimum = {15 * em, 4 * em},
            .secondMinimum = {11 * em, hintOf(info, {bounds.w, 0}).h}});
        Mk::wg2::layout(list, split.first);
        Mk::wg2::layout(info, split.second);
    }
};

struct Library {
    static constexpr auto title = "54  /  素材库";
    Mk::View<Library> window;
    std::vector<int> ids;
    int selected = -1;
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
        if (selected < 0) return;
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
