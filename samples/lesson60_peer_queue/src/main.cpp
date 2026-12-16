import std;
import mkui;
import peer.messages;
import peer.screen;

int main() {
    using Owner = Mk::Window<Peer>;
    std::weak_ptr<Owner> watchA, watchB;
    Mk::Sender<Request> toA, toB;
    int result{};
    {
        // 两个强引用只存在于入口。为了观测释放才在本课使用 shared_ptr。
        auto a = std::make_shared<Owner>(Mk::Floating{}.size(660, 390), "A · 录音");
        auto b = std::make_shared<Owner>(Mk::Floating{}.size(660, 390), "B · 校对");
        watchA = a;
        watchB = b;
        toA = a->endpoint<Request>();
        toB = b->endpoint<Request>();
        a->business().requests = toB;
        a->business().replies = b->endpoint<Reply>();
        b->business().requests = toA;
        b->business().replies = a->endpoint<Reply>();
        a->show();
        b->show();
        result = Mk::engine().run();
        std::println("逻辑窗口已关闭，A 与 B 的 C++ 拥有者仍在作用域内");
    }
    // 端点仍在作用域外存活。它们既不能让窗口续命，也不会重新开启窗口。
    const bool lateA = toA.post(Request{0, "迟到 A"});
    const bool lateB = toB.post(Request{0, "迟到 B"});
    std::println("拥有者过期 A={} B={}，迟到投递 A={} B={}，业务析构数={}",
        watchA.expired(), watchB.expired(), lateA, lateB, Peer::destroyed);
    return result;
}
