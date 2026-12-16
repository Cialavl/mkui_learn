import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "禁用按钮";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        );
    }

    void init() {
        window["go"_id].onClick([this] {
            window["status"_id].text = "正在运行";
            window["go"_id].enabled = false;
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
