import std;
import mkui;
using namespace Mk::ui;

struct Editor {
    static constexpr auto title = "编辑器";
    auto layout() { return button("show"_id, "显示检查器"); }
};

struct Inspector {
    static constexpr auto title = "属性";
    auto layout() { return label("info"_id, "检查器"); }
};

int main() {
    Mk::Window<Editor> editor;
    Mk::Window<Inspector> inspector(editor, Mk::Floating{}.size(340, 220));
    editor.root().onClick([peer = inspector.weak(), &editor] {
        if (peer) peer.show();
        else editor.root().label = "检查器已关闭";
    });
    editor.show();
    return Mk::engine().run();
}
