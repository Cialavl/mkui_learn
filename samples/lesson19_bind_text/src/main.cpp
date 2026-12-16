import std;
import mkui;
using namespace Mk::ui;

struct Demo {
    static constexpr auto title = "字段绑定";
    std::string status = "来自数据";

    auto layout() {
        return column("root"_id).margin(20).spacing(12).children(
            label("status"_id, "等待开始"),
            button("go"_id, "开始")
        ).bind("status"_id, status);
    }
};

int main() {
    Mk::Window<Demo> app;
    app.show();
    return Mk::engine().run();
}
