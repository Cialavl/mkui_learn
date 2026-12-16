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
    static constexpr auto title = "输入";
    auto layout() { return inputTextString("memo"_id); }
};

int main() {
    Mk::Window<Editor> editor;
    Mk::Window<Preview> preview(editor, Mk::Floating{}.size(400, 220));
    editor.root().onChange = [send = preview.endpoint<Text>()](const std::string& text) {
        if (!send.post(Text{text})) std::println("预览未接收此次更新");
    };
    editor.show();
    preview.show();
    return Mk::engine().run();
}
