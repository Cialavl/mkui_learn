import std;
import mkui;
using namespace Mk::ui;

struct Transcript {
    static constexpr auto title = "53  /  字幕修订";
    Mk::View<Transcript> window;
    struct Draft { std::string line; std::string speaker; };
    std::array<Draft, 2> drafts;
    int scene{};
    bool wantsDetails = true;
    static constexpr float margin = 16, gap = 12;
    static constexpr float scenesEm = 7, editorEm = 17, detailsEm = 10;
    int columns{};

    auto layout() {
        return column("root"_id).margin(margin).spacing(gap).children(
            row("tools"_id).margin(0).children(
                label("title"_id, "字幕修订"), button("toggle"_id, "切换属性栏")),
            row("body"_id).margin(0).spacing(gap).children(
                column("scenes"_id).margin(0).children(
                    label("track"_id, "段落"), button("a"_id, "01  开场"),
                    button("b"_id, "02  片尾")),
                card("editor"_id).margin(0).padding(14).child(
                    column("fields"_id).margin(0).children(
                        label("heading"_id, "当前段落 · 开场"),
                        inputTextString("line"_id), label("note"_id, "切换宽度会保留草稿"))),
                column("details"_id).margin(0).children(
                    label("heading"_id, "说话人"), inputTextString("speaker"_id),
                    label("hint"_id, "仅当前会话有效"))),
            label("status"_id, ""));
    }

    void selectScene(int index) {
        scene = index;
        auto& body = window["body"_id];
        auto& editor = body["editor"_id].child;
        editor["heading"_id].text = scene == 0 ? "当前段落 · 开场" : "当前段落 · 片尾";
        editor["line"_id].setText(drafts[scene].line);
        body["details"_id]["speaker"_id].setText(drafts[scene].speaker);
    }

    void arrange() {
        const float width = metrics::availRegion().x - 2 * margin;
        const float em = metrics::fontSize();
        const float two = (scenesEm + editorEm) * em + gap;
        const float three = two + detailsEm * em + gap;
        const int next = width < two ? 1 : width < three ? 2 : 3;
        if (columns == next) return;
        columns = next;
        showSidebars();
    }

    void showSidebars() {
        auto& body = window["body"_id];
        setVisible(body["scenes"_id], columns >= 2);
        setVisible(body["details"_id], wantsDetails && columns == 3);
        const auto state = !wantsDetails ? "手动收起" : columns < 3 ? "空间不足" : "展开";
        window["status"_id].text = std::format("属性栏 · {}", state);
    }

    void init() {
        window.host().setScalePolicy({});
        auto& body = window["body"_id];
        setStretch(body, 1);
        setSizeOverrides(body["scenes"_id], {.fixedWEm = scenesEm});
        setSizeOverrides(body["details"_id], {.fixedWEm = detailsEm});
        setStretch(body["editor"_id], 1);
        body["editor"_id].child["line"_id].placeholder = "输入草稿";
        body["details"_id]["speaker"_id].placeholder = "例如 主播 A";
        body["editor"_id].child["line"_id].onChange = [this](const std::string& text) {
            drafts[scene].line = text;
        };
        body["details"_id]["speaker"_id].onChange = [this](const std::string& text) {
            drafts[scene].speaker = text;
        };
        body["scenes"_id]["a"_id].onClick([this] { selectScene(0); });
        body["scenes"_id]["b"_id].onClick([this] { selectScene(1); });
        window["tools"_id]["toggle"_id].onClick([this] {
            wantsDetails = !wantsDetails;
            showSidebars();
        });
        window.onFrame([this] { arrange(); });
    }
};

int main() {
    Mk::Window<Transcript> app(Mk::Floating{}.size(1100, 510).minimumClientSize({380, 320}));
    app.show();
    return Mk::engine().run();
}
