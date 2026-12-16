import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "静态查找";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("title"_id, "按 ID 查找"),
            row("pair"_id).children(label("left"_id, "左"), label("right"_id, "右"))
        );
    }

    void init() {
        window.find("right"_id).text = "找到了";
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
