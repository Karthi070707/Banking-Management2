#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <stdexcept>

namespace utils {

struct FileHandler {
    static void ensureDir(const std::string &path) {
        try {
            std::filesystem::path p(path);
            if (!p.empty()) {
                auto parent = p.parent_path();
                if (!parent.empty() && !std::filesystem::exists(parent))
                    std::filesystem::create_directories(parent);
            }
        } catch (...) {}
    }

    static std::vector<std::string> readAllLines(const std::string &path) {
        std::vector<std::string> lines;
        std::ifstream in(path);
        if (!in) return lines;
        std::string line;
        while (std::getline(in, line)) lines.push_back(line);
        return lines;
    }

    static bool appendLine(const std::string &path, const std::string &line) {
        ensureDir(path);
        std::ofstream out(path, std::ios::app);
        if (!out) return false;
        out << line << '\n';
        return true;
    }

    static bool overwriteLines(const std::string &path, const std::vector<std::string> &lines) {
        ensureDir(path);
        std::ofstream out(path, std::ios::trunc);
        if (!out) return false;
        for (auto &l : lines) out << l << '\n';
        return true;
    }
};

}

