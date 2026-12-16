import std;
import mkui;
using namespace Mk::ui;

struct Editor {
    static constexpr auto title = "编辑";
    Mk::View<Editor> window;
    auto layout() {
        return column("root"_id).margin(16).children(
            inputText<64>("note"_id), button("hide"_id, "隐藏"));
    }
    void init() {
        window["hide"_id].onClick([this] { window.hide(); });
    }
};

struct Tools {
    static constexpr auto title = "工具";
    auto layout() { return button("show"_id, "显示编辑器"); }
};

int main() {
    Mk::Window<Tools> tools;
    Mk::Window<Editor> editor(tools, Mk::Floating{}.size(380, 240));
    tools.root().onClick([&editor] { editor.show(); });
    tools.show();
    editor.show();
    return Mk::engine().run();
}
