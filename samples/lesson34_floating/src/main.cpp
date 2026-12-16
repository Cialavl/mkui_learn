import std;
import mkui;
using namespace Mk::ui;

struct Editor {
    static constexpr auto title = "编辑器";
    auto layout() { return label("text"_id, "主窗口"); }
};

struct Inspector {
    static constexpr auto title = "属性";
    auto layout() { return label("info"_id, "检查器"); }
};

int main() {
    Mk::Window<Editor> editor;
    Mk::Window<Inspector> inspector(editor, Mk::Floating{}.size(320, 220));
    editor.show();
    inspector.show();
    return Mk::engine().run();
}
