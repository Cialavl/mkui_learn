import std;
import mkui;
using namespace Mk::ui;

struct Facets {
    static constexpr auto title = "51  /  素材筛选";
    struct Clip { const char* name; unsigned tags; };
    const std::array<Clip, 6> clips{{
        {"雨夜", 1|4}, {"窗边对白", 2|4}, {"现场乐队", 1|8},
        {"干声旁白", 2|8}, {"山间风声", 1|4|8}, {"采访", 2|4|8}
    }};
    unsigned mask{};
    Mk::View<Facets> window;

    auto layout() {
        return column("root"_id).margin(18).spacing(12).children(
            label("hint"_id, "选择多个条件时，素材要同时满足它们"),
            wrap("tags"_id, button("stereo"_id, "双声道"),
                button("mono"_id, "单声道"), button("outdoor"_id, "户外实录"),
                button("clean"_id, "已降噪"), button("clear"_id, "清空条件")),
            separator("line"_id), label("count"_id, ""), textWrapped("result"_id));
    }

    void refresh() {
        auto& tags = window["tags"_id];
        tags["stereo"_id].label = mask & 1 ? "已选 · 双声道" : "双声道";
        tags["mono"_id].label = mask & 2 ? "已选 · 单声道" : "单声道";
        tags["outdoor"_id].label = mask & 4 ? "已选 · 户外实录" : "户外实录";
        tags["clean"_id].label = mask & 8 ? "已选 · 已降噪" : "已降噪";
        std::string names;
        int count{};
        for (const auto& clip : clips) {
            if ((clip.tags & mask) != mask) continue;
            if (count++) names += "    /    ";
            names += clip.name;
        }
        window["count"_id].text = std::format("匹配 {} / {} 条", count, clips.size());
        window["result"_id].text = count ? names : "条件冲突，试着取消一个选项";
    }

    void init() {
        auto& tags = window["tags"_id];
        tags.spacing = 10;
        tags["stereo"_id].onClick([this] { mask ^= 1; refresh(); });
        tags["mono"_id].onClick([this] { mask ^= 2; refresh(); });
        tags["outdoor"_id].onClick([this] { mask ^= 4; refresh(); });
        tags["clean"_id].onClick([this] { mask ^= 8; refresh(); });
        tags["clear"_id].onClick([this] { mask = 0; refresh(); });
        refresh();
    }
};

int main() {
    Mk::Window<Facets> app(Mk::Floating{}.size(790, 420));
    app.show();
    return Mk::engine().run();
}
