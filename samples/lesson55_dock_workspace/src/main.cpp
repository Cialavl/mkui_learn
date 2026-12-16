import std;
import mkui;
using namespace Mk::ui;

struct Shell {
    static constexpr auto title = "55  /  停靠工作区";
    Mk::View<Shell> window;
    std::string snapshot;
    auto layout() {
        return row("tools"_id).margin(6).spacing(8).children(
            button("save"_id, "记住"), button("load"_id, "恢复"),
            button("float"_id, "浮动 / 停回属性"), button("toggle"_id, "切换日志"),
            label("note"_id, "当前会话"));
    }
    void init() {
        setSizeOverrides(window.root(), {.fixedH = 52});
        window.host().setLayoutKey("shell");
        window["save"_id].onClick([this] {
            snapshot = window.host().saveWorkspace();
            window["note"_id].text = "已记住布局";
        });
        window["load"_id].onClick([this] {
            const bool ok = !snapshot.empty() && window.host().restoreWorkspace(snapshot);
            window["note"_id].text = ok ? "已请求恢复" : "没有可恢复的布局";
        });
    }
};

struct Pane {
    std::string title;
    Mk::View<Pane> window;
    explicit Pane(std::string name) : title(std::move(name)) {}
    auto layout() {
        return column("pane"_id).margin(12).children(
            label("heading"_id, title), inputTextString("draft"_id));
    }
    void init() {
        window["draft"_id].placeholder = "输入一段用于辨认的文字";
        window.onCloseRequest([] { return Mk::CloseAction::Hide; });
    }
};

int main() {
    Mk::Window<Shell> shell(Mk::Floating{}.size(1240, 780));
    Mk::Window<Pane> library(shell, Mk::Embedded::left(210).limits(160, 360), "素材库");
    Mk::Window<Pane> editor(shell, Mk::Embedded::fill(), "编辑区");
    Mk::Window<Pane> inspector(shell, Mk::Embedded::right(280).limits(180, 440), "属性");
    Mk::Window<Pane> log(shell, Mk::Embedded::bottom(150).limits(90, 300), "日志");
    library.host().setLayoutKey("library");
    editor.host().setLayoutKey("editor");
    inspector.host().setLayoutKey("inspector");
    log.host().setLayoutKey("log");

    shell["float"_id].onClick([panel = inspector.weak()] {
        if (auto* host = panel.getWindow()) {
            if (!host->visible()) panel.show();
            else if (host->embedded()) panel.floatOut(Mk::Floating{}.size(420, 320).center());
            else panel.dock(Mk::Embedded::right(280).limits(180, 440));
        }
    });
    shell["toggle"_id].onClick([panel = log.weak()] {
        if (auto* host = panel.getWindow()) {
            if (host->visible()) panel.hide();
            else panel.show();
        }
    });
    shell.show();
    library.show();
    editor.show();
    inspector.show();
    log.show();
    return Mk::engine().run();
}
