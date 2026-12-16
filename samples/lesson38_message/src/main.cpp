import std;
import mkui;
using namespace Mk::ui;

struct Text { std::string value; };

struct Preview {
    static constexpr auto title = "预览";
    Mk::View<Preview> window;
    auto layout() { return label("value"_id, "尚未收到消息"); }

    void onMessage(Text text) {
        window.root().text = std::move(text.value);
    }
};

struct Editor {
    static constexpr auto title = "发送端";
    auto layout() { return button("send"_id, "发送"); }
};

int main() {
    Mk::Window<Editor> editor;
    Mk::Window<Preview> preview(editor, Mk::Embedded::right(260));
    editor.root().onClick([send = preview.endpoint<Text>()] {
        if (!send.post(Text{"你好"})) std::println("消息没有入队");
    });
    editor.show();
    preview.show();
    return Mk::engine().run();
}
