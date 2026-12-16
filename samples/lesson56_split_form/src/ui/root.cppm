export module setup.ui;
import std;
import mkui;
import setup.source;
import setup.format;
import setup.summary;

export namespace SetupUI {
    auto layout() {
        using namespace Mk::ui;
        return column("root"_id).margin(20).spacing(16).children(
            SourceUI::layout(), FormatUI::layout(), SummaryUI::layout());
    }
}
