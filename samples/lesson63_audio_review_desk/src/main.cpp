import std;
import mkui;
import desk.messages;
import desk.studio;
import desk.history;

// 两个窗口可能位于不同 DPI 的屏幕。文字按各自字号计算，边距和波形保留像素尺寸。
void configureWindow(Mk::WindowCore& host, Mk::wg2::Size em, Mk::ClientPixels fixed) {
    host.setScalePolicy({});
    host.onFrame([&host, em, fixed] {
        const float font = Mk::wg2::metrics::fontSize();
        const Mk::ClientPixels minimum{
            fixed.width + int(std::ceil(em.w * font)),
            fixed.height + int(std::ceil(em.h * font))};
        if (host.minimumClientSize() != minimum)
            host.setMinimumClientSize(minimum);
    });
}

int main() {
    Mk::Window<Studio> studio(Mk::Floating{}.size(1280, 790));
    Mk::Window<History> history(studio, Mk::Floating{}.size(620, 470).center());
    configureWindow(studio.host(), {32, 12}, {112, 372});
    configureWindow(history.host(), {22, 7}, {60, 152});

    // 两个窗口的拥有者留在入口。成员只保存指向接收端的发送能力。
    studio->openHistory = history.endpoint<Audit::ShowHistory>();
    studio->archive = history.endpoint<Audit::Result>();
    history->recall = studio.endpoint<Audit::Recall>();
    studio->progress = studio.endpoint<Audit::Progress>();
    studio->completion = studio.endpoint<Audit::Result>();

    studio.show();
    return Mk::engine().run();
}
