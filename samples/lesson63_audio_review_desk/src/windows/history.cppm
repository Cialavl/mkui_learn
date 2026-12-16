export module desk.history;
import std;
import mkui;
import desk.messages;
import desk.ui;

export struct History {
    static constexpr auto title = "分析历史";
    Mk::View<History> window;
    Mk::Sender<Audit::Recall> recall;
    std::deque<Audit::Result> records;
    int selected = -1;

    auto layout() { return DeskUI::history(); }

    void init() {
        using namespace Mk::ui;
        window.onCloseRequest([] { return Mk::CloseAction::Hide; });
        auto& list = window["records"_id];
        setStretch(list, 1);
        list.selected = &selected;
        list.text = [this](int row) {
            const auto& item = records.at(row);
            const auto& ticket = item.ticket;
            const auto& s = ticket.settings;
            return std::format("#{}   {}   {:.0f}%–{:.0f}%   增益 {:.2f}   峰值 {:.3f}",
                ticket.number, Audit::names[s.clip], s.start * 100, s.end * 100, s.gain, item.peak);
        };
        list.onSelect = [this](int row) {
            selected = records.at(row).ticket.number;
            window["status"_id].text = std::format("已选择记录 #{}", selected);
        };
        window["actions"_id]["hide"_id].onClick([this] { window.hide(); });
        window["actions"_id]["recall"_id].enabled = false;
        window["actions"_id]["recall"_id].onClick([this] {
            const auto it = std::ranges::find_if(records, [this](const auto& record) {
                return record.ticket.number == selected;
            });
            if (it == records.end()) {
                window["status"_id].text = "请先选择有效记录";
                return;
            }
            const bool ok = recall.post(Audit::Recall{selected, it->ticket.settings});
            window["status"_id].text = ok ? "恢复请求已入队" : "主窗口暂不可用";
        });
    }

    void onMessage(Audit::ShowHistory) { window.show(); }

    void onMessage(Audit::Result result) {
        using namespace Mk::ui;
        records.push_front(std::move(result));
        if (records.size() > 12) records.pop_back();
        std::vector<int> keys;
        for (const auto& record : records) keys.push_back(record.ticket.number);
        if (std::ranges::find(keys, selected) == keys.end()) selected = keys.front();
        auto& list = window["records"_id];
        list.rowCount = int(keys.size());
        list.rowKeys = std::move(keys);
        list.scrollTo = 0;
        window["actions"_id]["recall"_id].enabled = true;
        window["status"_id].text = std::format("保留最近 {} 条    已选 #{}", records.size(), selected);
    }
};
