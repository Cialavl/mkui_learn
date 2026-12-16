import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "多份资源";
    std::string prefix = "批次 ";
    int count{};
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        ).bind("go"_id, prefix, count);
    }

    void init() {
        window["go"_id].onClick([this] {
            auto& go = window["go"_id];
            auto& number = *go.resource<int>();
            window["status"_id].text = *go.resource<std::string>() + std::to_string(++number);
        });
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
