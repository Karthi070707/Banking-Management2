#pragma once
#include "../models/Account.h"
#include <vector>
#include <mutex>
#include <optional>
#include <sstream>
#include "../utils/FileHandler.h"
#include "../constants/AppConstants.h"

namespace repositories {

class AccountRepository {
public:
    explicit AccountRepository(
        const std::string &filePath = constants::DATA_DIR + "accounts.dat"
    ) : filePath_(filePath) {
        load();
    }

    void add(const models::Account &a) {
        std::lock_guard<std::mutex> g(mutex_);
        accounts_.push_back(a);
        utils::FileHandler::appendLine(filePath_, serialize(a));   // ✅ FIXED
    }

    std::optional<models::Account> findById(const std::string &id) {
        std::lock_guard<std::mutex> g(mutex_);
        for (const auto &a : accounts_) {
            if (a.id == id)
                return a;
        }
        return std::nullopt;
    }

    bool update(const models::Account &a) {
        std::lock_guard<std::mutex> g(mutex_);
        for (auto &acc : accounts_) {
            if (acc.id == a.id) {
                acc = a;
                saveAll();
                return true;
            }
        }
        return false;
    }

    std::vector<models::Account> listAll() {
        std::lock_guard<std::mutex> g(mutex_);
        return accounts_;
    }

private:
    void load() {
        auto lines = utils::FileHandler::readAllLines(filePath_);
        for (const auto &l : lines) {
            auto a = deserialize(l);
            if (a.has_value())
                accounts_.push_back(*a);
        }
    }

    void saveAll() {
        std::vector<std::string> lines;
        for (const auto &a : accounts_)
            lines.push_back(serialize(a));

        utils::FileHandler::overwriteLines(filePath_, lines);   // ✅ FIXED
    }

    static std::string serialize(const models::Account &a) {
        std::ostringstream o;
        o << a.id << '|'
          << a.userId << '|'
          << static_cast<int>(a.type) << '|'
          << a.balance;
        return o.str();
    }

    static std::optional<models::Account> deserialize(const std::string &s) {
        std::istringstream i(s);
        models::Account a;
        std::string token;

        if (!std::getline(i, a.id, '|')) return std::nullopt;
        if (!std::getline(i, a.userId, '|')) return std::nullopt;
        if (!std::getline(i, token, '|')) return std::nullopt;

        try {
            a.type = static_cast<models::AccountType>(std::stoi(token));
        } catch (...) {
            return std::nullopt;
        }

        if (!std::getline(i, token, '|')) return std::nullopt;

        try {
            a.balance = std::stod(token);
        } catch (...) {
            a.balance = 0.0;
        }

        return a;
    }

    std::string filePath_;
    std::vector<models::Account> accounts_;
    std::mutex mutex_;
};

} // namespace repositories