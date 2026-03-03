#pragma once
#include <string>
#include <iostream>

namespace services {

class NotificationService {
public:
    static void notifyUser(const std::string &userId, const std::string &message) {
        // Minimal placeholder: print to stdout. Replace with email/sms in real app.
        std::cout << "Notify[" << userId << "]: " << message << std::endl;
    }
};

}
