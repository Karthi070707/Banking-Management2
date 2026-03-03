#pragma once
#include <optional>
#include <string>
#include "../models/Transaction.h"

namespace repositories {
    using models::Transaction;

    class ITransactionRepository {
    public:
        virtual ~ITransactionRepository() = default;
        virtual void add(const Transaction &t) = 0;
        virtual std::optional<Transaction> findById(const std::string &id) = 0;
    };
}
