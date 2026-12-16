import mkui;
using namespace Mk::ui;

auto actions() {
    return fragment(button("start"_id, "开始"), button("pause"_id, "暂停"));
}

struct Demo {
    static constexpr auto title = "同级片段";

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
