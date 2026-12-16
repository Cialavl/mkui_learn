import std;
import mkui;
using namespace Mk::ui;

struct Job {
    std::string result;
    void start() { result = "训练已启动"; }
};

struct TaskPanel {
    std::string title;
    Mk::View<TaskPanel> ui{};

    auto layout() {
        return column("panel"_id).spacing(6).children(
            label("name"_id, title), button("start"_id, "开始"));
    }

    void connect(Job& job) {
        ui["start"_id].onClick([this, &job] {
            job.start();
            ui["name"_id].text = job.result;
        });
    }
};

struct Demo {
    static constexpr auto title = "可选接线";
    Job training;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            component("train"_id, TaskPanel{"训练"}).connect(training),
            component("infer"_id, TaskPanel{"推理"})
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
