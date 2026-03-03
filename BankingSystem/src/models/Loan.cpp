#include "../../include/models/Loan.h"
#include <sstream>

namespace models {

std::string Loan::serialize() const {
	std::ostringstream o;
	o << id << '|' << userId << '|' << principal << '|' << interest << '|' << static_cast<int>(status);
	return o.str();
}

std::optional<Loan> Loan::deserialize(const std::string &s) {
	std::istringstream i(s);
	Loan l;
	std::string token;
	if (!std::getline(i, l.id, '|')) return std::nullopt;
	if (!std::getline(i, l.userId, '|')) return std::nullopt;
	if (!std::getline(i, token, '|')) return std::nullopt; try { l.principal = std::stod(token); } catch(...) { l.principal = 0.0; }
	if (!std::getline(i, token, '|')) return std::nullopt; try { l.interest = std::stod(token); } catch(...) { l.interest = 0.0; }
	if (!std::getline(i, token, '|')) return std::nullopt; try { l.status = static_cast<LoanStatus>(std::stoi(token)); } catch(...) {}
	return l;
}

}
