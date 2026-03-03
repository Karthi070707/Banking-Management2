#include "../../include/models/Transaction.h"
#include <sstream>

namespace models {

std::string Transaction::serialize() const {
	std::ostringstream o;
	o << id << '|' << fromAccountId << '|' << toAccountId << '|' << amount << '|' << static_cast<int>(type) << '|' << timestamp;
	return o.str();
}

std::optional<Transaction> Transaction::deserialize(const std::string &s) {
	std::istringstream i(s);
	Transaction t;
	std::string token;
	if (!std::getline(i, t.id, '|')) return std::nullopt;
	if (!std::getline(i, t.fromAccountId, '|')) return std::nullopt;
	if (!std::getline(i, t.toAccountId, '|')) return std::nullopt;
	if (!std::getline(i, token, '|')) return std::nullopt; try { t.amount = std::stod(token); } catch(...) { t.amount = 0.0; }
	if (!std::getline(i, token, '|')) return std::nullopt; try { t.type = static_cast<TransactionType>(std::stoi(token)); } catch(...) {}
	if (!std::getline(i, t.timestamp, '|')) return std::nullopt;
	return t;
}

}
