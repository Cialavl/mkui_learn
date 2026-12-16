import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "横向排列";

    auto layout() {
        return row("root"_id).margin(20).spacing(12).children(
            label("first"_id, "左方"),
            label("last"_id, "右方")
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
