#pragma once
#include "../models/Loan.h"
#include <vector>
#include <mutex>
#include <optional>
#include <sstream>
#include "../utils/FileHandler.h"
#include "../constants/AppConstants.h"

namespace repositories {

class LoanRepository {
public:
    explicit LoanRepository(const std::string &filePath = constants::DATA_DIR + "loans.dat") : filePath_(filePath) {
        load();
    }

    void add(const models::Loan &l) {
        std::lock_guard<std::mutex> g(mutex_);
        loans_.push_back(l);
        utils::FileHandler::appendLine(filePath_, l.serialize());
    }

    std::vector<models::Loan> listAll() {
        std::lock_guard<std::mutex> g(mutex_);
        return loans_;
    }

    std::optional<models::Loan> findById(const std::string &id) {
        std::lock_guard<std::mutex> g(mutex_);
        for (auto &l : loans_) if (l.id == id) return l;
        return std::nullopt;
    }

private:
    void load() {
        auto lines = utils::FileHandler::readAllLines(filePath_);
        for (auto &ln : lines) {
            auto l = models::Loan::deserialize(ln);
            if (l.has_value()) loans_.push_back(*l);
        }
    }

    std::string filePath_;
    std::vector<models::Loan> loans_;
    std::mutex mutex_;
};

} // namespace repositories
