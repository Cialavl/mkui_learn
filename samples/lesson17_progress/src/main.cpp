import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "进度条";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            progressBar("progress"_id),
            button("go"_id, "开始")
        );
    }

    void init() {
        window["go"_id].onClick([this] {
            window["progress"_id].value = 0.4f;
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
