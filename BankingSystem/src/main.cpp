#include <iostream>
#include <memory>
#include <string>
#include <chrono>
#include <ctime>

#include "utils/Logger.h"
#include "utils/IdGenerator.h"
#include "repositories/UserRepository.h"
#include "repositories/AccountRepository.h"
#include "repositories/TransactionRepository.h"
#include "services/AuthService.h"
#include "services/AccountService.h"
#include "repositories/LoanRepository.h"
#include "services/LoanService.h"
#include "services/NotificationService.h"

using namespace std::string_literals;

std::string currentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return std::string(buf);
}

void printMenu() {
    std::cout << "\n--- BankingSystem CLI ---\n";
    std::cout << "1) Register user\n";
    std::cout << "2) Create account for user\n";
    std::cout << "3) Deposit\n";
    std::cout << "4) Withdraw\n";
    std::cout << "5) View user\n";
    std::cout << "6) View account\n";
    std::cout << "7) List accounts\n";
    std::cout << "8) List users\n";
    std::cout << "9) Apply loan\n";
    std::cout << "10) List loans\n";
    std::cout << "11) Exit\n";
    std::cout << "Choose: ";
}

int main() {
    using namespace utils;
    Logger::info("BankingSystem starting...");

    auto userRepo = std::make_shared<repositories::UserRepository>();
    auto accountRepo = std::make_shared<repositories::AccountRepository>();
    auto txRepo = std::make_shared<repositories::TransactionRepository>();
    auto loanRepo = std::make_shared<repositories::LoanRepository>();

    services::AuthService auth(userRepo);
    services::AccountService acctSvc(accountRepo);
    services::LoanService loanSvc(accountRepo, loanRepo);

    bool running = true;
    while (running) {
        printMenu();
        int choice = 0; if (!(std::cin >> choice)) { std::cin.clear(); std::cin.ignore(10000,'\n'); continue; }
        if (choice == 1) {
            std::string name,email,password;
            std::cout << "Name: "; std::cin >> std::ws; std::getline(std::cin, name);
            std::cout << "Email: "; std::getline(std::cin, email);
            std::cout << "Password (plain): "; std::getline(std::cin, password);
            try {
                auto u = auth.registerUser(name,email,password);
                Logger::info("Registered user: " + u.id);
            } catch (const std::exception &e) {
                Logger::error(std::string("Failed to register user: ") + e.what());
            }
        } else if (choice == 2) {
            std::string userId; std::cout << "User ID: "; std::cin >> userId;
            auto maybe = userRepo->findById(userId);
            if (!maybe) { Logger::error("User not found"); continue; }
            auto a = acctSvc.createAccount(userId);
            Logger::info("Created account: " + a.id + " for user " + userId);
        } else if (choice == 3 || choice == 4) {
            std::string accId; double amt; 
            std::cout << "Account ID: "; std::cin >> accId; 
            std::cout << "Amount: "; std::cin >> amt;
            
            // Validate amount
            if (amt <= 0) { Logger::error("Amount must be positive"); continue; }
            
            auto maybe = accountRepo->findById(accId);
            if (!maybe) { Logger::error("Account not found"); continue; }
            auto acc = *maybe;
            
            // Get user and ask for password
            auto user = userRepo->findById(acc.userId);
            if (!user) { Logger::error("User not found for this account"); continue; }
            std::string password; std::cout << "Password: "; std::cin >> password;
            if (password != user->passwordHash) { Logger::error("Invalid password"); continue; }
            
            // Check balance for withdrawal
            if (choice == 4) {
                if (acc.balance < amt) { 
                    Logger::error("Insufficient balance. Current: " + std::to_string(acc.balance)); 
                    continue; 
                }
                acc.balance -= amt;
            } else {
                acc.balance += amt;
            }
            
            if (!acctSvc.updateAccount(acc)) { Logger::error("Failed to update account"); continue; }
            models::Transaction t; 
            t.id = utils::IdGenerator::next(); 
            t.fromAccountId = choice==4?accId:""; 
            t.toAccountId = choice==3?accId:""; 
            t.amount = amt; 
            t.type = choice==3?models::TransactionType::Deposit:models::TransactionType::Withdrawal; 
            t.timestamp = currentTimestamp();
            txRepo->add(t);
            Logger::info(std::string("Transaction recorded: ") + t.id + " | New balance: " + std::to_string(acc.balance));
        } else if (choice == 5) {
            std::string userId; std::cout << "User ID: "; std::cin >> userId;
            auto u = userRepo->findById(userId);
            if (!u) { Logger::error("User not found"); continue; }
            std::cout << "User: " << u->id << " name=" << u->name << " email=" << u->email << "\n";
        } else if (choice == 6) {
            std::string accId; std::cout << "Account ID: "; std::cin >> accId;
            auto a = accountRepo->findById(accId);
            if (!a) { Logger::error("Account not found"); continue; }
            std::cout << "Account: " << a->id << " user=" << a->userId << " balance=" << a->balance << "\n";
        } else if (choice == 7) {
            auto all = accountRepo->listAll();
            for (auto &a : all) std::cout << a.id << "\tuser=" << a.userId << "\tbalance=" << a.balance << "\n";
        } else if (choice == 8) {
            auto all = userRepo->listAll();
            for (auto &u : all) std::cout << u.id << "\t" << u.name << "\t" << u.email << "\n";
        } else if (choice == 9) {
            // Apply loan
            std::string userId; double principal; double annualInterest; int termMonths;
            std::cout << "User ID: "; std::cin >> userId;
            std::cout << "Principal: "; std::cin >> principal;
            std::cout << "Annual interest percent: "; std::cin >> annualInterest;
            std::cout << "Term (months): "; std::cin >> termMonths;
            auto user = userRepo->findById(userId);
            if (!user) { Logger::error("User not found"); continue; }
            auto loan = loanSvc.applyLoan(userId, principal, annualInterest, termMonths);
            Logger::info("Loan applied: " + loan.id);
        } else if (choice == 10) {
            auto loans = loanSvc.listAll();
            for (auto &l : loans) std::cout << l.id << "\tuser=" << l.userId << " principal=" << l.principal << " interest=" << l.interest << "\n";
        } else if (choice == 11) {
            running = false;
        }
    }

    Logger::info("Exiting.");
    return 0;
}
