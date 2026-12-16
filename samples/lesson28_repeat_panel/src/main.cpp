import std;
import mkui;
using namespace Mk::ui;

struct TaskPanel {
    std::string title;

    auto layout() {
        return column("panel"_id).spacing(6).children(
            label("name"_id, title), button("start"_id, "开始"));
    }
};

struct Demo {
    static constexpr auto title = "三个面板";

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            component("train"_id, TaskPanel{"训练"}),
            component("infer"_id, TaskPanel{"推理"}),
            component("download"_id, TaskPanel{"下载"})
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
