#pragma once
#include <string>
#include <optional>

namespace models {

enum class UserRole { Customer, Teller, Manager };

class User {
public:
    User() = default;
    User(std::string id, std::string name, std::string email, std::string passwordHash, UserRole role = UserRole::Customer)
        : id(std::move(id)), name(std::move(name)), email(std::move(email)), passwordHash(std::move(passwordHash)), role(role) {}

    std::string serialize() const;
    static std::optional<User> deserialize(const std::string &s);

    std::string id;
    std::string name;
    std::string email;
    std::string passwordHash;
    UserRole role{UserRole::Customer};
};

}
