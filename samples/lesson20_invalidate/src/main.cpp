import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "通知失效";
    std::string status = "等待开始";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        ).bind("status"_id, status);
    }

    void init() {
        window["go"_id].onClick([this] {
            status = "运行中";
            window["status"_id].invalidate();
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
