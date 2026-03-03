#pragma once
#include <optional>
#include <string>
#include "../models/Account.h"

namespace repositories {
    using models::Account;

    class IAccountRepository {
    public:
        virtual ~IAccountRepository() = default;
        virtual void add(const Account &a) = 0;
        virtual std::optional<Account> findById(const std::string &id) = 0;
        virtual bool update(const Account &a) = 0;
    };
}
