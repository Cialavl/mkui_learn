import std;
import mkui;
using namespace Mk::ui;

struct ProjectForm {
    static constexpr auto title = "48  /  新建声音工程";
    Mk::View<ProjectForm> window;
    // 完整名称和短名称使用相同索引，缩放时无需重建控件或重置选项。
    static constexpr const char* rates[]{"48 kHz（录音室）", "24 kHz（语音）"};
    static constexpr const char* shortRates[]{"48 kHz", "24 kHz"};
    static constexpr const char* channels[]{"立体声（左右声道）", "单声道（旁白）"};
    static constexpr const char* shortChannels[]{"立体声", "单声道"};
    int rate{}, channel{};
    bool backup = true;

    auto layout() {
        return column("root"_id).margin(18).spacing(12).children(
            label("heading"_id, "工程信息"),
            scroll("form"_id,
                row("project"_id).margin(0).spacing(12).children(
                    label("key"_id, "名称"), inputTextString("entry"_id)),
                row("speaker"_id).margin(0).spacing(12).children(
                    label("key"_id, "说话人编号"), inputTextString("entry"_id)),
                row("folder"_id).margin(0).spacing(12).children(
                    label("key"_id, "本地素材目录"), inputTextString("entry"_id)),
                separator("line"_id),
                row("format"_id).margin(0).spacing(10).children(
                    combo("rate"_id), combo("channels"_id), checkBox("backup"_id)),
                label("width"_id, "")),
            button("preview"_id, "预览工程摘要"),
            label("summary"_id, "只预览文字，不访问磁盘"));
    }

    void arrange(float width) {
        auto& form = window["form"_id];
        const float key = std::ceil(std::max({
            hintOf(form["project"_id]["key"_id], {}).w,
            hintOf(form["speaker"_id]["key"_id], {}).w,
            hintOf(form["folder"_id]["key"_id], {}).w}));
        setFixedWidth(form["project"_id]["key"_id], key);
        setFixedWidth(form["speaker"_id]["key"_id], key);
        setFixedWidth(form["folder"_id]["key"_id], key);

        auto& format = form["format"_id];
        auto& hz = format["rate"_id];
        auto& ch = format["channels"_id];
        auto& save = format["backup"_id];
        const float toggle = std::ceil(hintOf(save, {}).w);
        const float each = (width - toggle - 2 * format.spacing.get()) / 2;
        // 始终量完整名称，避免上一帧的短名称让门槛来回变化。
        const float needed = std::max({hz.requiredWidth(rates[0]), hz.requiredWidth(rates[1]),
                                       ch.requiredWidth(channels[0]), ch.requiredWidth(channels[1])});
        const bool compact = each < needed;
        hz.items = compact ? shortRates : rates;
        ch.items = compact ? shortChannels : channels;
        setFixedWidth(save, toggle);
        setFixedWidth(hz, std::max(0.f, each));
        setFixedWidth(ch, std::max(0.f, each));
        form["width"_id].text = std::format("净宽 {:.0f} px   /   {}", width,
            compact ? "短名称" : "完整名称");
    }

    void init() {
        window.host().setScalePolicy({});
        auto& form = window["form"_id];
        form.spacing = 12;
        form.padding = Vec2{12, 12};
        setStretch(form, 1);
        setShrinkPriority(form, 1);
        auto field = [](auto& line, const char* hint) {
            setRequireFullText(line["key"_id]);
            setStretch(line["entry"_id], 1);
            line["entry"_id].placeholder = hint;
        };
        field(form["project"_id], "清晨电台");
        field(form["speaker"_id], "S01");
        field(form["folder"_id], "D:/Audio");
        auto& format = form["format"_id];
        format["rate"_id].name = "##rate";
        format["rate"_id].current = &rate;
        format["rate"_id].count = int(std::size(rates));
        format["channels"_id].name = "##channels";
        format["channels"_id].current = &channel;
        format["channels"_id].count = int(std::size(channels));
        format["backup"_id].name = "保留原音";
        format["backup"_id].checked = &backup;
        form.onContentWidth = [this](float width) { arrange(width); };
        window["preview"_id].onClick([this] {
            auto& fields = window["form"_id];
            std::string summary;
            for (const char* value : {fields["project"_id]["entry"_id].c_str(),
                                      fields["speaker"_id]["entry"_id].c_str(),
                                      fields["folder"_id]["entry"_id].c_str()}) {
                if (*value) summary += std::format("{} · ", value);
            }
            window["summary"_id].text = summary + std::format("{}  {}  {}",
                shortRates[rate], shortChannels[channel], backup ? "保留原音" : "仅处理结果");
        });
    }
};

int main() {
    Mk::Window<ProjectForm> app(Mk::Floating{}.size(820, 440).minimumClientSize({460, 270}));
    app.show();
    return Mk::engine().run();
}
