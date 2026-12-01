#include "httplib.h"
#include "json.hpp"

#include "data.h"
#include "logger.h"

#include <iostream>

int main() {
    httplib::Client cli("http://localhost:8080");

    while (true) {
        Contact contact;

        std::cout << "New contact:\n";
        std::cout << "First name: ";
        std::getline(std::cin, contact.firstName);
        std::cout << "Last name: ";
        std::getline(std::cin, contact.lastName);
        std::cout << "Phone: ";
        std::getline(std::cin, contact.phone);

        nlohmann::json json = contact;
        std::string body = json.dump();
        
        if (auto res = cli.Post("/contacts", body, "application/json")) {
            if (res->status == 200) {
                Logger::log().message("Sent ok");
            } else {
                Logger::log().message("Status is ", res->status);
            }
        } else {
            Logger::log().message("No response from server: ", httplib::to_string(res.error()));
        }
    }

    return 0;
}
