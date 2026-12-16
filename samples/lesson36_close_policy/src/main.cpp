import std;
import mkui;
using namespace Mk::ui;

struct Tools {
    static constexpr auto title = "工具";
    auto layout() { return button("show"_id, "显示检查器"); }
};

struct Inspector {
    static constexpr auto title = "检查器";
    Mk::View<Inspector> window;
    auto layout() { return inputText<64>("note"_id); }
    void init() {
        window.onCloseRequest([] { return Mk::CloseAction::Hide; });
    }
};

int main() {
    Mk::Window<Tools> tools;
    Mk::Window<Inspector> inspector(tools, Mk::Floating{}.size(380, 240));
    tools.root().onClick([&inspector] { inspector.show(); });
    tools.show();
    inspector.show();
    return Mk::engine().run();
}
