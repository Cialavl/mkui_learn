import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "两层路径";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("title"_id, "左右位置"),
            row("pair"_id).children(label("left"_id, "左"), label("right"_id, "右"))
        );
    }

    void init() {
        window["pair"_id]["right"_id].text = "右边已更新";
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
