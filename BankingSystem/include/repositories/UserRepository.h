#pragma once
#include "IUserRepository.h"
#include <vector>
#include <mutex>
#include <sstream>
#include "../utils/FileHandler.h"
#include "../constants/AppConstants.h"

namespace repositories {

class UserRepository : public IUserRepository {
public:
    explicit UserRepository(const std::string &filePath = constants::DATA_DIR + "users.dat") : filePath_(filePath) {
        load();
    }

    void add(const models::User &u) override {
        std::lock_guard<std::mutex> g(mutex_);
        users_.push_back(u);
        utils::FileHandler::appendLine(filePath_, serialize(u));
    }

    std::optional<models::User> findById(const std::string &id) override {
        std::lock_guard<std::mutex> g(mutex_);
        for (auto &u : users_) if (u.id == id) return u;
        return std::nullopt;
    }

    std::vector<models::User> listAll() {
        std::lock_guard<std::mutex> g(mutex_);
        return users_;
    }

private:
    void load() {
        auto lines = utils::FileHandler::readAllLines(filePath_);
        for (auto &l : lines) {
            auto u = deserialize(l);
            if (u.has_value()) users_.push_back(*u);
        }
    }

    static std::string serialize(const models::User &u) {
        std::ostringstream o;
        o << u.id << '|' << u.name << '|' << u.email << '|' << u.passwordHash << '|' << static_cast<int>(u.role);
        return o.str();
    }

    static std::optional<models::User> deserialize(const std::string &s) {
        std::istringstream i(s);
        std::string token;
        models::User u;
        if (!std::getline(i, u.id, '|')) return std::nullopt;
        if (!std::getline(i, u.name, '|')) return std::nullopt;
        if (!std::getline(i, u.email, '|')) return std::nullopt;
        if (!std::getline(i, u.passwordHash, '|')) return std::nullopt;
        if (!std::getline(i, token, '|')) return std::nullopt;
        try { u.role = static_cast<models::UserRole>(std::stoi(token)); } catch(...){}
        return u;
    }

    std::string filePath_;
    std::vector<models::User> users_;
    std::mutex mutex_;
};

}
