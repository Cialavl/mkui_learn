import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "点击事件";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        );
    }

    void init() {
        window["go"_id].onClick([this] {
            window["status"_id].text = "已开始";
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
