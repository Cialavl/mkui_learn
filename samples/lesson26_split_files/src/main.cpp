import mkui;
import learn.actions;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "拆分文件";

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("title"_id, "任务"),
            actions()
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
