
#include "../../include/models/User.h"
#include <sstream>

namespace models {

std::string User::serialize() const {
	std::ostringstream o;
	o << id << '|' << name << '|' << email << '|' << passwordHash << '|' << static_cast<int>(role);
	return o.str();
}

std::optional<User> User::deserialize(const std::string &s) {
	std::istringstream i(s);
	User u;
	std::string token;
	if (!std::getline(i, u.id, '|')) return std::nullopt;
	if (!std::getline(i, u.name, '|')) return std::nullopt;
	if (!std::getline(i, u.email, '|')) return std::nullopt;
	if (!std::getline(i, u.passwordHash, '|')) return std::nullopt;
	if (!std::getline(i, token, '|')) return std::nullopt;
	try { u.role = static_cast<UserRole>(std::stoi(token)); } catch(...) {}
	return u;
}

}
