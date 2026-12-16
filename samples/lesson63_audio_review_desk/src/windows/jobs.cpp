module desk.studio;
import std;
import mkui;
import desk.ui;
import desk.messages;
import desk.analyser;

using namespace Mk::ui;

void Studio::status(std::string text) {
    window["footer"_id]["commands"_id]["state"_id].text = std::move(text);
}

void Studio::setBusy(bool busy) {
    auto& commands = window["footer"_id]["commands"_id];
    commands["analyse"_id].enabled = !busy;
    commands["cancel"_id].enabled = busy;
}

void Studio::start() {
    if (active) return;
    const Audit::Ticket ticket{++serial, revision, clips[selected]};
    active = ticket.number;
    setBusy(true);
    status(std::format("任务 #{}    正在分析版本 {}", active, revision));
    window["footer"_id]["progress"_id].value = 0.f;
    worker = Audit::analyse(ticket, progress, completion);
}

void Studio::onMessage(Audit::Progress event) {
    if (event.number != active) return;
    window["footer"_id]["progress"_id].value = event.percent / 100.f;
}

void Studio::onMessage(Audit::Result result) {
    if (result.ticket.number != active) return;
    active = 0;
    setBusy(false);
    if (result.cancelled) {
        status("分析已取消");
        return;
    }

    const bool saved = archive.post(result);
    window["footer"_id]["progress"_id].value = 1.f;
    if (result.ticket.revision != revision) {
        status(saved ? "设置已变化，旧结果只送往历史窗" : "设置已变化，历史消息未入队");
        return;
    }

    auto& info = window["body"_id]["inspector"_id];
    info["peak"_id].text = std::format("峰值  {:.3f}", result.peak);
    info["rms"_id].text = std::format("均方根  {:.3f}", result.rms);
    info["level"_id].value = std::min(result.peak, 1.f);
    info["verdict"_id].text = result.peak > 1.f ? "超过单位峰值，建议降低增益" : "未超过单位峰值";
    status(saved ? "分析完成，历史消息已入队" : "分析完成，历史消息未入队");
}

void Studio::onMessage(Audit::Recall recall) {
    const int index = recall.settings.clip;
    if (index < 0 || index >= int(clips.size())) return;
    clips[index] = recall.settings;
    choose(index);
    status(std::format("已恢复记录 #{} 的参数，请重新分析", recall.number));
}
