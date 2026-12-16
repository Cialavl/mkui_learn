import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "两个页面";

    auto layout() {
        return pageBook("pages"_id).pages(
            page("first"_id, "概览", label("title"_id, "这是概览")),
            page("second"_id, "详情", label("title"_id, "这是详情"))
        );
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
