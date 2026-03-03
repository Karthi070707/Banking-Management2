#pragma once
#include <string>
#include <chrono>
#include <optional>

namespace models {

enum class TransactionType { Deposit, Withdrawal, Transfer };

class Transaction {
public:
    std::string id;
    std::string fromAccountId;
    std::string toAccountId;
    double amount{0.0};
    TransactionType type{TransactionType::Transfer};
    std::string timestamp;

    std::string serialize() const;
    static std::optional<Transaction> deserialize(const std::string &s);
};

}
