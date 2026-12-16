import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "输入昵称";

    auto layout() {
        return inputText<64>("nick"_id);
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
