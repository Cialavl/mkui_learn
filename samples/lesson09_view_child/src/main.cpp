import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "子项";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("first"_id, "上方"),
            label("last"_id, "下方")
        );
    }

    void init() {
        window["last"_id].text = "已选择第二行";
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
