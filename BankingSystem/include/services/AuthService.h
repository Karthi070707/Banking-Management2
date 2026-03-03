#pragma once
#include "../models/User.h"
#include "../utils/IdGenerator.h"
#include "../utils/Validator.h"
#include <string>
#include <stdexcept>
#include <memory>
#include "../repositories/IUserRepository.h"

namespace services {

class AuthService {
public:
    explicit AuthService(std::shared_ptr<repositories::IUserRepository> repo) : repo_(repo) {}

    models::User registerUser(const std::string &name, const std::string &email, const std::string &passwordHash) {
        if (!utils::Validator::isEmail(email)) {
            throw std::invalid_argument("Invalid email");
        }
        models::User u(utils::IdGenerator::next(), name, email, passwordHash);
        repo_->add(u);
        return u;
    }

private:
    std::shared_ptr<repositories::IUserRepository> repo_;
};

}
