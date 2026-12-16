export module learn.actions;
import mkui;

export auto actions() {
    using namespace Mk::ui;
    return fragment(button("start"_id, "开始"), button("pause"_id, "暂停"));
}
