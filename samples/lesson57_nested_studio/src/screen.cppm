export module edit.screen;
import std;
import mkui;
import edit.ui;

export struct ClipEditor {
    static constexpr auto title = "57  /  多文件剪辑室";
    Mk::View<ClipEditor> window;
    struct Clip { std::string name; int seconds; float frequency; float gain = 1; int cursor{}; };
    std::array<Clip, 3> clips{{{"旁白", 15, .09f}, {"环境声", 32, .03f}, {"配乐", 46, .21f}}};
    std::vector<float> samples = std::vector<float>(640);
    int current{};
    bool focused{};

    auto layout() { return EditorUI::layout(); }
    void init();
    void choose(int id);
    void seek(int seconds);
    void redraw();
    void focus(bool enabled);
};
