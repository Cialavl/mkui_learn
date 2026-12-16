export module peer.screen;
import std;
import mkui;
import peer.messages;
import peer.ui;

export struct Peer {
    static inline int destroyed{};
    std::string title;
    Mk::Sender<Request> requests;
    Mk::Sender<Reply> replies;
    unsigned next{};
    Mk::View<Peer> window;
    explicit Peer(std::string name) : title(std::move(name)) {}
    ~Peer() { ++destroyed; std::println("业务析构  {}", title); }
    auto layout() { return PeerUI::layout(); }

    void init() {
        using namespace Mk::ui;
        window["name"_id].text = title;
        window["draft"_id].setText("请检查第 3 段");
        window["actions"_id]["send"_id].onClick([this] {
            const unsigned id = ++next;
            const bool accepted = requests.post(Request{id, window["draft"_id].c_str()});
            window["outbound"_id].text = accepted
                ? std::format("请求 #{} 已入队，等待对方处理", id)
                : std::format("请求 #{} 未入队，对方已关闭或队列不可用", id);
        });
        window["actions"_id]["close"_id].onClick([this] { window.close(); });
    }

    void onMessage(Request request) {
        using namespace Mk::ui;
        window["inbound"_id].text = std::format("收到 #{}    {}", request.serial, request.text);
        if (!replies.post(Reply{request.serial, title + " 已处理"}))
            window["inbound"_id].text = "已处理，回执未入队";
    }

    void onMessage(Reply reply) {
        using namespace Mk::ui;
        // 回执是终点。若在这里再发起请求，消息会无休止地来回发送。
        window["ack"_id].text = std::format("回执 #{}    {}", reply.serial, reply.text);
    }
};
