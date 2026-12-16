import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "长文本";
    Mk::View<Demo> window;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            inputTextString("memo"_id),
            label("echo"_id, "等待输入")
        );
    }

    void init() {
        window["memo"_id].onChange = [this](const std::string& text) {
            window["echo"_id].text = text;
        };
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
