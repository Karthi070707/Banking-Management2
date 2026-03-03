#pragma once
#include <string>
#include <filesystem>
#include <vector>

namespace constants {

// Resolve a sensible data directory at runtime. This function checks a few
// candidate relative paths (common working directories like `build/` or the
// project root) and returns the first existing directory. If none exist it
// will attempt to create `../data` and return that path.
inline std::string getDataDir() {
    namespace fs = std::filesystem;
    std::vector<std::string> candidates = {"./data", "../data", "data", "build/data"};

    for (auto &c : candidates) {
        fs::path p(c);
        if (fs::exists(p) && fs::is_directory(p)) {
            std::string s = p.string();
            if (!s.empty() && s.back() != fs::path::preferred_separator) s.push_back(fs::path::preferred_separator);
            return s;
        }
    }

    // None of the candidates existed — try to create `../data`
    fs::path p = "../data";
    try {
        fs::create_directories(p);
    } catch (...) {}
    std::string s = p.string();
    if (!s.empty() && s.back() != fs::path::preferred_separator) s.push_back(fs::path::preferred_separator);
    return s;
}

// Convenience inline variable preserved for backward compatibility.
inline const std::string DATA_DIR = getDataDir();

} // namespace constants
