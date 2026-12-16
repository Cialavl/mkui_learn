import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "外边距";

    auto layout() {
        return column("root"_id).margin(20).children(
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
