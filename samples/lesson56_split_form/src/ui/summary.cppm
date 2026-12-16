export module setup.summary;
import std;
import mkui;

export namespace SummaryUI {
    auto layout() {
        using namespace Mk::ui;
        return card("summary"_id).margin(0).padding(12).child(
            column("summaryBody"_id).margin(0).spacing(10).children(
                label("result"_id, "录制参数"),
                label("bytes"_id, "预计空间"),
                button("reset"_id, "恢复默认参数")));
    }
}
