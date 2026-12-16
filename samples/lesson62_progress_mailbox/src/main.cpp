import std;
import mkui;
using namespace Mk::ui;

struct Wake {};
struct Finished { int total; int failures; };

struct Mailbox {
    std::mutex mutex;
    int latest{};
    bool pending{};

    bool publish(int value, const Mk::Sender<Wake>& wake) {
        {
            std::lock_guard guard(mutex);
            latest = value;
            if (pending) return true;    // 已有通知负责让 UI 读取最新值
            pending = true;
        }
        if (wake.post(Wake{})) return true;
        std::lock_guard guard(mutex);
        pending = false;                 // 本次没有成功排队，下一次允许重新通知
        return false;
    }

    int consume() {
        std::lock_guard guard(mutex);
        pending = false;
        return latest;
    }
};

struct Monitor {
    static constexpr auto title = "62  /  高频进度";
    static constexpr int total = 50000;
    std::shared_ptr<Mailbox> mailbox = std::make_shared<Mailbox>();
    int deliveries{};
    Mk::View<Monitor> window;

    auto layout() {
        return column("root"_id).margin(24).spacing(14).children(
            label("heading"_id, "批量扫描    /    50 000 条模拟记录"),
            progressBar("bar"_id), label("latest"_id, "尚未收到通知"),
            label("stats"_id, "等待扫描结束"), button("close"_id, "结束并关闭"));
    }

    void init() {
        window["close"_id].onClick([this] { window.close(); });
    }

    void onMessage(Wake) {
        const int value = mailbox->consume();
        ++deliveries;
        window["bar"_id].value = float(value) / total;
        window["latest"_id].text = std::format("已扫描 {} 条    UI 收到 {} 次唤醒", value, deliveries);
    }

    void onMessage(Finished result) {
        // 完成事件独立交付。即使最后一次进度通知失败，也有最终值。
        window["bar"_id].value = 1.f;
        window["latest"_id].text = std::format("已扫描 {} 条    UI 收到 {} 次唤醒", result.total, deliveries);
        window["stats"_id].text = std::format("合并或未投递 {} 次中间进度    入队失败 {} 次",
            result.total - deliveries, result.failures);
    }
};

int main() {
    Mk::Window<Monitor> monitor(Mk::Floating{}.size(800, 320));
    monitor.show();
    std::jthread worker([box = monitor->mailbox, wake = monitor.endpoint<Wake>(),
                         finish = monitor.endpoint<Finished>()](std::stop_token stop) {
        int failures{};
        for (int i = 1; i <= Monitor::total; ++i) {
            if (stop.stop_requested()) return;
            if (!box->publish(i, wake)) ++failures;
            if (i % 100 == 0) std::this_thread::sleep_for(std::chrono::milliseconds(4));
        }
        if (!finish.post(Finished{Monitor::total, failures}))
            std::println("完成事件未入队，窗口可能已退出");
    });
    return Mk::engine().run();
}
