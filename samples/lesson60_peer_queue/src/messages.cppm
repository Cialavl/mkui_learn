export module peer.messages;
import std;

export struct Request { unsigned serial; std::string text; };
export struct Reply { unsigned serial; std::string text; };
