import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "切换数据源";
    std::string first = "第一个模型";
    std::string second = "第二个模型";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        ).bind("status"_id, first);
    }

    void init() {
        window["go"_id].onClick([this] {
            window["status"_id].rebind(second);
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
