#include "../../include/models/Account.h"
#include <sstream>

namespace models {

std::string Account::serialize() const {
	std::ostringstream o;
	o << id << '|' << userId << '|' << static_cast<int>(type) << '|' << balance;
	return o.str();
}

std::optional<Account> Account::deserialize(const std::string &s) {
	std::istringstream i(s);
	Account a;
	std::string token;
	if (!std::getline(i, a.id, '|')) return std::nullopt;
	if (!std::getline(i, a.userId, '|')) return std::nullopt;
	if (!std::getline(i, token, '|')) return std::nullopt;
	try { a.type = static_cast<AccountType>(std::stoi(token)); } catch(...) {}
	if (!std::getline(i, token, '|')) return std::nullopt;
	try { a.balance = std::stod(token); } catch(...) { a.balance = 0.0; }
	return a;
}

}
