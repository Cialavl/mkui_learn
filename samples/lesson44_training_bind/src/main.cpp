import std;
import mkui;
using namespace Mk::ui;

namespace TrainingUI {
    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            progressBar("progress"_id),
            button("start"_id, "开始")
        );
    }
}

struct Training {
    static constexpr auto title = "训练";
    std::string status = "等待开始";
    float progress = 0.0f;
    Mk::View<Training> window;

    auto layout() {
        return TrainingUI::layout()
            .bind("status"_id, status)
            .bind("progress"_id, progress);
    }

    void init() {
        window["start"_id].onClick([this] {
            status = "正在训练";
            progress = 0.4f;
            window["status"_id].invalidate();
            window["progress"_id].invalidate();
        });
    }
};

int main() {
    Mk::Window<Training> app;
    app.show();
    return Mk::engine().run();
}
