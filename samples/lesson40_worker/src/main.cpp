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
int main() {
    Mk::Window<Preview> preview;
    preview.show();
    std::jthread worker([send = preview.endpoint<Text>()](std::stop_token stop) {
        for (int i = 0; i < 10; ++i) {
            if (stop.stop_requested()) return;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        if (!send.post(Text{"计算完成"})) std::println("结果未入队");
    });
    return Mk::engine().run();
}
