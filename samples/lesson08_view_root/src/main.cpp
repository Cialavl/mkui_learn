import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "根控件";
    Mk::View<Demo> window;

    auto layout() {
        return label("notice"_id, "尚未初始化");
    }

    void init() {
        window.root().text = "已经就绪";
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
