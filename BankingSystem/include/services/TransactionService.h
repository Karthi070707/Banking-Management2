#pragma once
#include "../models/Transaction.h"
#include "../models/Account.h"
#include <vector>

namespace services {

class TransactionService {
public:
    void record(const models::Transaction &t) {
        txs_.push_back(t);
    }
private:
    std::vector<models::Transaction> txs_;
};

}
