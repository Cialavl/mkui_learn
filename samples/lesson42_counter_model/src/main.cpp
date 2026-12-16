import std;
import mkui;

namespace CounterUI {
    auto layout() {
        using namespace Mk::ui;
        return column("root"_id)
            .margin(20)
            .spacing(12)
            .children(
                label("title"_id, "计数器"),
                label("value"_id, "0"),
                row("buttons"_id)
                    .margin(0)
                    .spacing(8)
                    .children(
                        button("add"_id, "增加"),
                        button("sub"_id, "减少"),
                        button("reset"_id, "重置")
                    )
            );
    }
}

struct CounterModel {
    std::int64_t value{};

    void add() {
        if (value < std::numeric_limits<std::int64_t>::max()) ++value;
    }
    void sub() {
        if (value > std::numeric_limits<std::int64_t>::min()) --value;
    }
    void reset() { value = 0; }
};

struct Counter {
    static constexpr auto title = "计数器";

    CounterModel model;
    Mk::View<Counter> window;

    auto layout() {
        return CounterUI::layout();
    }

    void init() {
        using namespace Mk::ui;
        auto& buttons = window["buttons"_id];
        buttons["add"_id].onClick([this] { model.add(); refresh(); });
        buttons["sub"_id].onClick([this] { model.sub(); refresh(); });
        buttons["reset"_id].onClick([this] { model.reset(); refresh(); });
        refresh();
    }

    void refresh() {
        using namespace Mk::ui;
        window["value"_id].text = std::to_string(model.value);
    }
};

using CounterWindow = Mk::Window<Counter>;

int main() {
    CounterWindow counter;
    counter.show();
    return Mk::engine().run();
}
