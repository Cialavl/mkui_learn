import std;
import mkui;
using namespace Mk::ui;

struct Training { std::string start() { return "训练已启动"; } };
struct Inference { std::string start() { return "推理已启动"; } };
struct Download { std::string start() { return "下载已启动"; } };

struct TaskPanel {
    std::string title;
    Mk::View<TaskPanel> ui{};

    auto layout() {
        return column("panel"_id).spacing(6).children(
            label("name"_id, title), button("start"_id, "开始"));
    }

    void connect(auto& job);
};

void TaskPanel::connect(auto& job) {
    ui["start"_id].onClick([this, &job] {
        ui["name"_id].text = job.start();
    });
}

struct Demo {
    static constexpr auto title = "三种业务";
    Training training;
    Inference inference;
    Download download;

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            component("train"_id, TaskPanel{"训练"}).connect(training),
            component("infer"_id, TaskPanel{"推理"}).connect(inference),
            component("download"_id, TaskPanel{"下载"}).connect(download)
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
