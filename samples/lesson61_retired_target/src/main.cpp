import std;
import mkui;
using namespace Mk::ui;

struct Rendered { int job; std::string text; };
struct Report { int job; bool accepted; };

struct Preview {
    static constexpr auto title = "结果预览";
    Mk::View<Preview> window;
    auto layout() {
        return column("root"_id).margin(20).children(
            label("id"_id, ""), label("result"_id, "这是一扇新的预览窗"));
    }
    void init() {
        auto id = window.id();
        window["id"_id].text = std::format("槽 {}    代次 {}", id.slot, id.generation);
    }
    void onMessage(Rendered value) {
        window["result"_id].text = std::format("任务 {}    {}", value.job, value.text);
    }
};

struct Console {
    static constexpr auto title = "61  /  迟到结果";
    Mk::View<Console> window;
    auto layout() {
        return column("root"_id).margin(18).spacing(12).children(
            label("target"_id, ""),
            button("start"_id, "启动延时任务，三秒后投递"),
            button("replace"_id, "关闭并重建预览窗"),
            button("compare"_id, "向上一扇和当前窗口分别投递"),
            label("job"_id, "等待启动"), label("compareResult"_id, ""));
    }
    void onMessage(Report report) {
        window["start"_id].enabled = true;
        window["job"_id].text = std::format("任务 {}    {}", report.job,
            report.accepted ? "已进入原目标的队列" : "原目标已失效或队列不可用");
    }
};

struct Session {
    Mk::Window<Console> panel{Mk::Floating{}.size(750, 460)};
    std::optional<Mk::Window<Preview>> preview;
    Mk::Sender<Rendered> previous;
    Mk::Sender<Rendered> current;
    int sequence{};
    std::jthread worker;

    void replace() {
        if (preview) {
            const auto old = preview->id();
            panel["compare"_id].enabled = true;
            panel["compareResult"_id].text = std::format("上一目标    槽 {}    代次 {}", old.slot, old.generation);
            previous = current;
            preview->close();
        }
        preview.reset();
        auto& target = preview.emplace(panel, Mk::Floating{}.size(490, 230).center());
        current = target.endpoint<Rendered>();
        auto id = target.id();
        panel["target"_id].text = std::format("当前目标    槽 {}    代次 {}", id.slot, id.generation);
        target.show();
    }

    void start() {
        const int job = ++sequence;
        panel["start"_id].enabled = false;
        panel["job"_id].text = "计时中，可立即重建预览窗";
        worker = std::jthread([job, target = current, report = panel.endpoint<Report>()](std::stop_token stop) {
            for (int tick = 0; tick < 60; ++tick) {
                if (stop.stop_requested()) return;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            if (stop.stop_requested()) return;
            const bool ok = target.post(Rendered{job, "处理完成"});
            if (!report.post(Report{job, ok})) std::println("主窗口已退出或队列不可用");
        });
    }

    void runActions() {
        panel["replace"_id].onClick([this] { replace(); });
        panel["start"_id].onClick([this] { start(); });
        panel["compare"_id].enabled = false;
        panel["compare"_id].onClick([this] {
            const bool old = previous.post(Rendered{0, "上一目标"});
            const bool live = current.post(Rendered{0, "当前目标"});
            panel["compareResult"_id].text = std::format("上一目标入队 {}    当前目标入队 {}", old, live);
        });
        panel.host().onClosing([this] { worker.request_stop(); });
        panel.show();
        replace();
    }
};

int main() {
    Session app;
    app.runActions();
    return Mk::engine().run();
}
