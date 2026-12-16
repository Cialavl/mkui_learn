export module desk.studio;
import std;
import mkui;
import desk.messages;
import desk.ui;

export struct Studio {
    static constexpr auto title = "63  /  声音审校室";
    Mk::View<Studio> window;
    Mk::Sender<Audit::ShowHistory> openHistory;
    Mk::Sender<Audit::Result> archive;
    Mk::Sender<Audit::Progress> progress;
    Mk::Sender<Audit::Result> completion;

    std::array<Audit::Settings, 3> clips{{{0}, {1}, {2}}};
    std::vector<float> waveform = std::vector<float>(1024);
    int selected{};
    unsigned revision{};
    int serial{};
    int active{};
    bool focusMode{};
    std::jthread worker;

    auto layout() { return DeskUI::workspace(); }
    void init();
    void choose(int index);
    void editRange(float first, float last);
    void refresh();
    void start();
    void setBusy(bool busy);
    void status(std::string text);
    void onMessage(Audit::Progress event);
    void onMessage(Audit::Result result);
    void onMessage(Audit::Recall recall);
};
