#pragma once
#include <string>

namespace utils {
struct Validator {
    static bool isEmail(const std::string &s) {
        return s.find('@') != std::string::npos;
    }
};
}
