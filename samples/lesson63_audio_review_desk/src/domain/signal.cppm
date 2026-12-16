export module desk.signal;
import std;
import desk.messages;

export namespace Audit {
    // 每条素材由确定性的数学函数生成。前台和后台复用同一份波形定义。
    inline float sample(int clip, double x) {
        const double phase = x * 2.0 * std::numbers::pi;
        switch (clip) {
        case 0: return float(std::sin(phase * 24) * (0.6 + 0.4 * std::sin(phase * 3)));
        case 1: return float(0.4 * std::sin(phase * 37) + 0.18 * std::cos(phase * 91));
        default: return float(0.6 * std::sin(phase * 41) + 0.55 * std::sin(phase * 21));
        }
    }

    inline float selectedSample(const Settings& s, double t) {
        return s.gain * sample(s.clip, s.start + (s.end - s.start) * t);
    }
}
