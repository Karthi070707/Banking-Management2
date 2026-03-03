#pragma once
#include <optional>
#include <string>
#include "../models/User.h"

namespace repositories {
    using models::User;

    class IUserRepository {
    public:
        virtual ~IUserRepository() = default;
        virtual void add(const User &u) = 0;
        virtual std::optional<User> findById(const std::string &id) = 0;
    };
}
