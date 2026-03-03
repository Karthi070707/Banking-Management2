#pragma once
#include "../models/Transaction.h"
#include <vector>
#include <mutex>
#include <optional>
#include <sstream>
#include "../utils/FileHandler.h"
#include "../constants/AppConstants.h"

namespace repositories {

class TransactionRepository {
public:
    explicit TransactionRepository(const std::string &filePath = constants::DATA_DIR + "transactions.dat") : filePath_(filePath) {
        load();
    }

    void add(const models::Transaction &t) {
        std::lock_guard<std::mutex> g(mutex_);
        txs_.push_back(t);
        utils::FileHandler::appendLine(filePath_, serialize(t));
    }

    std::optional<models::Transaction> findById(const std::string &id) {
        std::lock_guard<std::mutex> g(mutex_);
        for (auto &t : txs_) if (t.id == id) return t;
        return std::nullopt;
    }

    std::vector<models::Transaction> listAll() {
        std::lock_guard<std::mutex> g(mutex_);
        return txs_;
    }

private:
    void load() {
        auto lines = utils::FileHandler::readAllLines(filePath_);
        for (auto &l : lines) {
            auto t = deserialize(l);
            if (t.has_value()) txs_.push_back(*t);
        }
    }

    static std::string serialize(const models::Transaction &t) {
        std::ostringstream o;
        o << t.id << '|' << t.fromAccountId << '|' << t.toAccountId << '|' << t.amount << '|' << static_cast<int>(t.type) << '|' << t.timestamp;
        return o.str();
    }

    static std::optional<models::Transaction> deserialize(const std::string &s) {
        std::istringstream i(s);
        models::Transaction t;
        std::string token;
        if (!std::getline(i, t.id, '|')) return std::nullopt;
        if (!std::getline(i, t.fromAccountId, '|')) return std::nullopt;
        if (!std::getline(i, t.toAccountId, '|')) return std::nullopt;
        if (!std::getline(i, token, '|')) return std::nullopt; try { t.amount = std::stod(token); } catch(...) { t.amount = 0.0; }
        if (!std::getline(i, token, '|')) return std::nullopt; try { t.type = static_cast<models::TransactionType>(std::stoi(token)); } catch(...) {}
        if (!std::getline(i, t.timestamp, '|')) return std::nullopt;
        return t;
    }

    std::string filePath_;
    std::vector<models::Transaction> txs_;
    std::mutex mutex_;
};

}
