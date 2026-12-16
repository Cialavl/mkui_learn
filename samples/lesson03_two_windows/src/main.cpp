import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "独立输入";

    auto layout() {
        return inputText<64>("nick"_id);
    }
};

int main() {
    Mk::Window<Demo> left;
    Mk::Window<Demo> right;
    left.show();
    right.show();
    return Mk::engine().run();
}
