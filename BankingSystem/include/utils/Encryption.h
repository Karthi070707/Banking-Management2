#pragma once
#include <string>

namespace utils {
struct Encryption {
    // Very small placeholder: DO NOT USE FOR REAL SECURITY.
    static std::string hash(const std::string &s) {
        std::hash<std::string> h;
        return std::to_string(h(s));
    }
};
}
