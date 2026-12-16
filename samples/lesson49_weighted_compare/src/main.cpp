import std;
import mkui;
using namespace Mk::ui;

struct Compare {
    static constexpr auto title = "49  /  台词校对";
    Mk::View<Compare> window;
    LayoutToken diagnostics;

    auto layout() {
        return column("root"_id).margin(16).spacing(10).children(
            wrap("modes"_id,
                button("left"_id, "原稿优先"), button("even"_id, "均衡"),
                button("right"_id, "修订优先"), button("inspect"_id, "查看分栏")),
            row("panes"_id).margin(0).spacing(12).children(
                card("a"_id).margin(0).padding(12).child(
                    column("content"_id).margin(0).children(
                        label("name"_id, "原稿"), inputTextString("line"_id))),
                card("b"_id).margin(0).padding(12).child(
                    column("content"_id).margin(0).children(
                        label("name"_id, "修订稿"), inputTextString("line"_id)))),
            label("rule"_id, ""), label("sizes"_id, ""), label("health"_id, ""));
    }

    void divide(int a, int b) {
        auto& panes = window["panes"_id];
        setStretch(panes["a"_id], float(a));
        setStretch(panes["b"_id], float(b));
        // 收缩优先级越大越先收缩，因此给权重较低的一栏设为 1。
        setShrinkPriority(panes["a"_id], a < b ? 1 : 0);
        setShrinkPriority(panes["b"_id], b < a ? 1 : 0);
        // 当前模式无需重复点击。诊断能区分禁用和被裁掉的命中区。
        auto& bar = window["modes"_id];
        setEnabled(bar["left"_id], a <= b);
        setEnabled(bar["even"_id], a != b);
        setEnabled(bar["right"_id], b <= a);
        const auto first = a == b ? "同步收缩" : a > b ? "先缩修订稿" : "先缩原稿";
        window["rule"_id].text = std::format("权重 {} / {}    {}", a, b, first);
    }

    void toggleDiagnostics() {
        auto& button = window["modes"_id]["inspect"_id];
        if (diagnostics) {
            diagnostics.reset();
            button.label = "查看分栏";
            window["sizes"_id].text = "";
            window["health"_id].text = "";
            return;
        }
        button.label = "关闭诊断";
        diagnostics = window.host().onLayoutIssue([this](const LayoutFrame& frame) {
            float left{}, right{};
            int available{}, disabled{}, clipped{};
            for (const auto& item : frame.records) {
                if (item.path.ends_with("/panes/a")) left = item.allocated.w;
                if (item.path.ends_with("/panes/b")) right = item.allocated.w;
                if (item.role != LayoutRole::Button) continue;
                switch (item.hitState()) {
                case LayoutHitState::Available: ++available; break;
                case LayoutHitState::Disabled: ++disabled; break;
                case LayoutHitState::Clipped: ++clipped; break;
                default: break; // 无提交数据或缓存回放时不推断命中状态
                }
            }
            window["sizes"_id].text = std::format("{:.0f} / {:.0f} px   ·   问题 {}  {}",
                left, right, frame.issues.size(), frame.issues.empty() ? "" : layoutIssueName(frame.issues.front().kind));
            window["health"_id].text = std::format("可点 {}    禁用 {}    裁空 {}", available, disabled, clipped);
        }, true);
    }

    void init() {
        window.host().setScalePolicy({});
        auto& panes = window["panes"_id];
        setStretch(panes, 1);
        setSizeOverrides(window["rule"_id], {.minHEm = 1.1f, .requireFullText = true});
        // 诊断文本本身允许省略，以免它改变下一帧的问题数。
        setSizeOverrides(window["sizes"_id], {.minHEm = 1.1f});
        setSizeOverrides(window["health"_id], {.minHEm = 1.1f});
        setSizeOverrides(panes["a"_id], {.minW = 150, .prefWEm = 15});
        setSizeOverrides(panes["b"_id], {.minW = 150, .prefWEm = 15});
        panes["a"_id].child["line"_id].setText("这里是原稿");
        panes["b"_id].child["line"_id].setText("这里是修订稿");
        auto& bar = window["modes"_id];
        bar["left"_id].onClick([this] { divide(2, 1); });
        bar["even"_id].onClick([this] { divide(1, 1); });
        bar["right"_id].onClick([this] { divide(1, 2); });
        bar["inspect"_id].onClick([this] { toggleDiagnostics(); });
        divide(1, 1);
    }
};

int main() {
    Mk::Window<Compare> app(Mk::Floating{}.size(960, 400).minimumClientSize({420, 390}));
    app.show();
    return Mk::engine().run();
}
