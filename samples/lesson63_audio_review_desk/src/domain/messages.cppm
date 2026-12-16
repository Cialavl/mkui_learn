export module desk.messages;
import std;

// 这个模块完全不依赖界面。历史记录只保存可重建的参数和数值。
export namespace Audit {
    struct Settings {
        int clip{};
        float start{};
        float end{1};
        float gain{1};
    };

    struct Ticket {
        int number;
        unsigned revision;
        Settings settings;
    };

    struct Progress { int number; int percent; };
    struct Result { Ticket ticket; float peak; float rms; bool cancelled; };
    struct ShowHistory {};
    struct Recall { int number; Settings settings; };

    inline constexpr std::array<const char*, 3> names{"清晨旁白", "城市环境", "乐队片段"};
}
