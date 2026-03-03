#pragma once
#include "../models/Account.h"
#include "../utils/IdGenerator.h"
#include "../repositories/AccountRepository.h"
#include <string>
#include <vector>
#include <memory>
#include <optional>

namespace services {

class AccountService {
public:
    explicit AccountService(std::shared_ptr<repositories::AccountRepository> repo) : repo_(repo) {}

    models::Account createAccount(const std::string &userId) {
        models::Account a;
        a.id = utils::IdGenerator::next();
        a.userId = userId;
        a.balance = 0.0;
        repo_->add(a);
        return a;
    }

    std::optional<models::Account> findById(const std::string &id) { return repo_->findById(id); }

    bool updateAccount(const models::Account &a) { return repo_->update(a); }

private:
    std::shared_ptr<repositories::AccountRepository> repo_;
};

}
