#pragma once
#include <atomic>
#include <string>

namespace utils {
class IdGenerator {
public:
    static std::string next() {
        static std::atomic_uint64_t counter{1};
        auto v = counter++;
        return "id_" + std::to_string(v);
    }
};
}
