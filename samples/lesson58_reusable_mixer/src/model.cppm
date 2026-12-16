export module mixer.model;
import std;

export struct Channel {
    std::string title;
    float gain = .75f;
    bool muted{};
    float effective() const { return muted ? 0.f : gain; }
};
