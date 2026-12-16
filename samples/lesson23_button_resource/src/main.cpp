import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "按钮绑定";
    int count{};
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        ).bind("go"_id, count);
    }

    void init() {
        window["go"_id].onClick([this] {
            int* value = window["go"_id].resource();
            window["status"_id].text = std::to_string(++*value);
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
