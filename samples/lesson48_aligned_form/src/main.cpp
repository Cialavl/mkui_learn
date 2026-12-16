import std;
import mkui;
using namespace Mk::ui;

struct ProjectForm {
    static constexpr auto title = "48  /  新建声音工程";
    Mk::View<ProjectForm> window;

    auto layout() {
        return column("form"_id).margin(24).spacing(14).children(
            label("heading"_id, "工程信息"),
            row("project"_id).margin(0).spacing(12).children(
                label("key"_id, "名称"), inputTextString("entry"_id)),
            row("speaker"_id).margin(0).spacing(12).children(
                label("key"_id, "说话人编号"), inputTextString("entry"_id)),
            row("folder"_id).margin(0).spacing(12).children(
                label("key"_id, "本地素材目录"), inputTextString("entry"_id)),
            separator("line"_id),
            button("preview"_id, "预览工程摘要"),
            label("summary"_id, "只预览文字，不访问磁盘"));
    }

    void init() {
        auto field = [](auto& line, const char* hint) {
            setSizeOverrides(line["key"_id], {.fixedW = 148});
            setStretch(line["entry"_id], 1);
            line["entry"_id].placeholder = hint;
        };
        field(window["project"_id], "清晨电台");
        field(window["speaker"_id], "S01");
        field(window["folder"_id], "D:/Audio");
        window["preview"_id].onClick([this] {
            window["summary"_id].text = std::format("{} · {} · {}",
                window["project"_id]["entry"_id].c_str(),
                window["speaker"_id]["entry"_id].c_str(),
                window["folder"_id]["entry"_id].c_str());
        });
    }
};

int main() {
    Mk::Window<ProjectForm> app(Mk::Floating{}.size(780, 370));
    app.show();
    return Mk::engine().run();
}
