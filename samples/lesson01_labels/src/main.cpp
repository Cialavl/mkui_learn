import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "第一行文字";

    auto layout() {
        return label("hello"_id, "你好，MKUI");
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
