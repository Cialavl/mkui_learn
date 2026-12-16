export module mixer.master;
import std;
import mkui;

export namespace MasterUI {
    auto layout() {
        using namespace Mk::ui;
        return column("master"_id).margin(0).spacing(10).children(
            label("level"_id, "主输出"), progressBar("sum"_id),
            button("reset"_id, "恢复全部声道"));
    }
}
