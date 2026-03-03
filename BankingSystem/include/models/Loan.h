#pragma once
#include <string>
#include <optional>

namespace models {

enum class LoanStatus { Pending, Active, Repaid };

class Loan {
public:
    std::string id;
    std::string userId;
    double principal{0.0};
    double interest{0.0};
    LoanStatus status{LoanStatus::Pending};

    std::string serialize() const;
    static std::optional<Loan> deserialize(const std::string &s);
};

}
