#pragma once
#include <string>
#include <chrono>
#include <ctime>

namespace utils {
struct DateTime {
    static std::string now() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
        return std::string(buf);
    }
};
}
