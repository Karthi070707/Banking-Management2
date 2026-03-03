#pragma once
#include "../models/Loan.h"
#include "../repositories/AccountRepository.h"
#include "../repositories/LoanRepository.h"
#include "../services/NotificationService.h"
#include "../utils/Finance.h"
#include <memory>
#include <vector>

namespace services {

class LoanService {
public:
    explicit LoanService(
        std::shared_ptr<repositories::AccountRepository> acctRepo,
        std::shared_ptr<repositories::LoanRepository> loanRepo
    ) : acctRepo_(acctRepo), loanRepo_(loanRepo) {}

    // Apply for a loan: create, persist, compute EMI and notify user.
    models::Loan applyLoan(const std::string &userId, double principal, double annualInterestPercent, int termMonths) {
        models::Loan l;
        l.id = "loan_" + std::to_string(++counter_);
        l.userId = userId;
        l.principal = principal;
        l.interest = annualInterestPercent;
        l.status = models::LoanStatus::Pending;

        // persist
        loanRepo_->add(l);

        // compute EMI and notify
        double emi = utils::computeEMI(principal, annualInterestPercent, termMonths);
        std::ostringstream msg;
        msg << "Loan applied: " << l.id << " principal=" << principal << " EMI=" << emi << " term_months=" << termMonths;
        services::NotificationService::notifyUser(userId, msg.str());

        return l;
    }

    std::vector<models::Loan> listAll() {
        return loanRepo_->listAll();
    }

private:
    std::shared_ptr<repositories::AccountRepository> acctRepo_;
    std::shared_ptr<repositories::LoanRepository> loanRepo_;
    static inline uint64_t counter_ = 0;
};

}
