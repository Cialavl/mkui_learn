export module peer.ui;
import std;
import mkui;

export namespace PeerUI {
    auto layout() {
        using namespace Mk::ui;
        return column("root"_id).margin(18).spacing(12).children(
            label("name"_id, ""), inputTextString("draft"_id),
            row("actions"_id).margin(0).children(
                button("send"_id, "发送给对面"), button("close"_id, "关闭本窗")),
            label("outbound"_id, "还没有发出请求"),
            label("inbound"_id, "还没有收到请求"),
            label("ack"_id, "还没有收到回执"));
    }
}
