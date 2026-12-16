import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "数值绑定";
    float progress = 0.25f;
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            progressBar("bar"_id),
            button("go"_id, "开始")
        ).bind("bar"_id, progress);
    }

    void init() {
        window["go"_id].onClick([this] {
            progress = 0.75f;
            window["bar"_id].invalidate();
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
