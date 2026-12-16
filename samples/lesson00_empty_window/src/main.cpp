import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "第一扇窗口";

    auto layout() {
        return column("root"_id).children();
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
