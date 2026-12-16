import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "成员函数";
    int count{};
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("value"_id, "0"),
            button("add"_id, "增加")
        );
    }

    void init() {
        window["add"_id].onClick([this] { increase(); });
    }

    void increase() {
        ++count;
        window["value"_id].text = std::to_string(count);
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
