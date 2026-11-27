#include "httplib.h"

#include <iostream>

int main() {
    httplib::Client cli("http://localhost:8080");

    if (auto res = cli.Get("/hi")) {
        if (res->status == 200) {
            std::cout << "Server response: " << res->body << std::endl;
        } else {
            std::cout << "HTTP error, status: " << res->status << std::endl;
        }
    } else {
        auto err = res.error();
        std::cout << "Request error: " << httplib::to_string(err) << std::endl;
    }

    return 0;
}
