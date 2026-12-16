import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "纵向排列";

    auto layout() {
        return column("root"_id).children(
            label("first"_id, "上方"),
            label("last"_id, "下方")
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
