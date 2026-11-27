#include "httplib.h"

#include <iostream>
#include <chrono>

using namespace std::chrono_literals;

int main() {
    httplib::Client cli("http://localhost:8080");

    cli.set_connection_timeout(500ms);
    cli.set_read_timeout(500ms);

    while (true) {
        auto start = std::chrono::steady_clock::now();
        auto res = cli.Get("/ping");
        auto end = std::chrono::steady_clock::now();

        auto rtt = std::chrono::duration_cast
            <std::chrono::milliseconds>(end - start).count();

        if (res && res->status == 200) {
            std::cout << "Pong from server in " << rtt << " ms\n";
        } else {
            std::cerr << "Timeout from server: " << httplib::to_string(res.error()) << "\n";
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
