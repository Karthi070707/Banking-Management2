#pragma once
#include <string>
#include <optional>
#include <cstdint>

namespace models {

enum class AccountType { Checking, Savings };

class Account {
public:
    std::string id;
    std::string userId;
    AccountType type{AccountType::Checking};
    double balance{0.0};

    std::string serialize() const;
    static std::optional<Account> deserialize(const std::string &s);
};

}
