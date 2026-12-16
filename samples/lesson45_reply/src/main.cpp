import std;
import mkui;
using namespace Mk::ui;

struct Open {};
struct SetStatus { std::string text; };

struct App {
    static constexpr auto title = "工作台";
    Mk::Sender<Open> openTraining;
    Mk::View<App> window;

    auto layout() {
        return column("root"_id).children(
            label("status"_id, "等待打开"), button("open"_id, "打开训练"));
    }

    void init() {
        window["open"_id].onClick([this] {
            if (!openTraining.post(Open{})) window["status"_id].text = "训练窗口不可用";
        });
    }

    void onMessage(SetStatus message) {
        window["status"_id].text = std::move(message.text);
    }
};

struct Training {
    static constexpr auto title = "训练";
    Mk::Sender<SetStatus> status;
    Mk::View<Training> window;

    auto layout() { return label("notice"_id, "已打开训练窗口"); }

    void init() {
        window.onCloseRequest([] { return Mk::CloseAction::Hide; });
    }

    void onMessage(Open) {
        window.show();
        (void)status.post(SetStatus{"训练窗口已打开"});
    }
};

int main() {
    Mk::Window<App> app;
    Mk::Window<Training> training(app, Mk::Floating{}.size(480, 320).center());
    app->openTraining = training.endpoint<Open>();
    training->status = app.endpoint<SetStatus>();
    app.show();
    return Mk::engine().run();
}
