import std;
import mkui;
using namespace Mk::ui;

struct Object {
    std::shared_ptr<Object> peer;
    std::weak_ptr<Object> observer;
};

// 模拟会在成员中长期保存回调的业务对象。
struct Listener {
    int hits{};
    std::function<int()> click;
};

struct OwnershipLab {
    static constexpr auto title = "59  /  引用关系实验";
    Mk::View<OwnershipLab> window;

    auto layout() {
        return column("root"_id).margin(22).spacing(16).children(
            label("intro"_id, "A 与 B 失去外部拥有者之后，还有谁持有它们？"),
            button("cycle"_id, "实验一    双向强引用，然后断开一条边"),
            label("before"_id, "等待观察"), label("after"_id, ""),
            separator("line"_id),
            button("weak"_id, "实验二    A 拥有 B，B 只观察 A"),
            label("safe"_id, "等待观察"),
            separator("divider"_id),
            button("callback"_id, "实验三    回调捕获自己的拥有者"),
            label("strong"_id, "等待观察"), label("weakCapture"_id, ""));
    }

    void init() {
        window["cycle"_id].onClick([this] {
            auto a = std::make_shared<Object>();
            auto b = std::make_shared<Object>();
            std::weak_ptr<Object> watchA = a, watchB = b;
            a->peer = b;
            b->peer = a;
            a.reset();
            b.reset();
            // 先保存观察值，再立刻断环。离开回调时不留下泄漏。
            const auto countA = watchA.use_count();
            const auto countB = watchB.use_count();
            if (auto hold = watchA.lock()) hold->peer.reset();
            window["before"_id].text = std::format("外部引用归零后    A 的强引用数 {}    B 的强引用数 {}",
                countA, countB);
            window["after"_id].text = std::format("断开 A 到 B 后    A 已释放 {}    B 已释放 {}",
                watchA.expired(), watchB.expired());
        });
        window["weak"_id].onClick([this] {
            auto a = std::make_shared<Object>();
            auto b = std::make_shared<Object>();
            std::weak_ptr<Object> watchA = a, watchB = b;
            a->peer = b;
            b->observer = a;
            a.reset();
            const bool backExpired = b->observer.expired();
            b.reset();
            window["safe"_id].text = std::format("反向观察失效 {}    A 已释放 {}    B 已释放 {}",
                backExpired, watchA.expired(), watchB.expired());
        });

        window["callback"_id].onClick([this] {
            // 对象拥有回调，回调又拥有对象。只有一个业务对象也可以形成环。
            auto owner = std::make_shared<Listener>();
            std::weak_ptr<Listener> watch = owner;
            owner->click = [owner] { return ++owner->hits; };
            owner.reset();
            const auto count = watch.use_count();
            if (auto hold = watch.lock()) hold->click = {};
            window["strong"_id].text = std::format("强捕获    剩余强引用 {}    清除回调后已释放 {}",
                count, watch.expired());

            // 留一份回调模拟迟到的通知。回调只在真正处理时短暂锁定对象。
            auto listener = std::make_shared<Listener>();
            std::weak_ptr<Listener> observer = listener;
            listener->click = [observer] {
                if (auto target = observer.lock()) return ++target->hits;
                return 0;
            };
            auto notify = listener->click;
            const int first = notify();
            listener.reset();
            const int late = notify();
            window["weakCapture"_id].text = std::format("弱捕获    首次命中 {}    对象已释放 {}    迟到命中 {}",
                first, observer.expired(), late);
        });
    }
};

int main() {
    Mk::Window<OwnershipLab> app(Mk::Floating{}.size(940, 650));
    app.show();
    return Mk::engine().run();
}
