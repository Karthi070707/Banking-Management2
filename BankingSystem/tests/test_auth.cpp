#include <cassert>
#include <memory>
#include <iostream>
#include <string>
#include "repositories/UserRepository.h"
#include "services/AuthService.h"

// Dynamic test harness for AuthService + UserRepository
// Usage:
// 1) Interactive: run without args and follow prompts.
// 2) Automated: run with `--auto "Name" email password` to register and assert existence.

int main(int argc, char **argv) {
    auto repo = std::make_shared<repositories::UserRepository>();
    services::AuthService auth(repo);

    if (argc == 5 && std::string(argv[1]) == "--auto") {
        std::string name = argv[2];
        std::string email = argv[3];
        std::string password = argv[4];
        auto u = auth.registerUser(name, email, password);
        auto found = repo->findById(u.id);
        assert(found.has_value());
        std::cout << "Auto test passed. Registered user id=" << u.id << "\n";
        return 0;
    }

    while (true) {
        std::cout << "\nTest Auth CLI:\n";
        std::cout << "1) Register user\n";
        std::cout << "2) Find user by id\n";
        std::cout << "3) List all users\n";
        std::cout << "4) Exit\n";
        std::cout << "Choose: ";
        int c = 0; if (!(std::cin >> c)) { std::cin.clear(); std::cin.ignore(10000,'\n'); continue; }
        if (c == 1) {
            std::string name,email,password;
            std::cout << "Name: "; std::cin >> std::ws; std::getline(std::cin, name);
            std::cout << "Email: "; std::getline(std::cin, email);
            std::cout << "Password: "; std::getline(std::cin, password);
            try {
                auto u = auth.registerUser(name, email, password);
                std::cout << "Registered user id=" << u.id << "\n";
            } catch (const std::exception &e) {
                std::cerr << "Registration failed: " << e.what() << "\n";
            }
        } else if (c == 2) {
            std::string id; std::cout << "User ID: "; std::cin >> id;
            auto u = repo->findById(id);
            if (!u) std::cout << "User not found\n";
            else std::cout << "User: " << u->id << "\t" << u->name << "\t" << u->email << "\n";
        } else if (c == 3) {
            auto all = repo->listAll();
            for (auto &u : all) std::cout << u.id << "\t" << u.name << "\t" << u.email << "\n";
        } else if (c == 4) {
            break;
        }
    }

    return 0;
}
