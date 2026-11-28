#include "httplib.h"
#include "logger.h"
#include "parser.h"

#include <iostream>
#include <chrono>

using namespace std::chrono_literals;

std::optional<uint64_t> parse_pong(std::string_view body);

int main() {
    httplib::Client cli("http://localhost:8080");

    cli.set_connection_timeout(500ms);
    cli.set_read_timeout(500ms);

    uint64_t ping = 0;

    while (true) {
        std::string url = "/ping?number=" + std::to_string(ping);

        auto start = std::chrono::steady_clock::now();
        auto res = cli.Get(url);
        auto end = std::chrono::steady_clock::now();

        auto rtt = std::chrono::duration_cast
            <std::chrono::milliseconds>(end - start).count();

        if (res && res->status == 200) {
            auto pong = parse_pong(res->body);
            if (pong) {
                Logger::log().message("Got pong ", pong.value(), " from server in ", rtt, " ms");
                if (ping == pong.value()) {
                    ping++;
                } else {
                    Logger::log().message("Ping is ", ping, ", but pong is ", pong.value());
                }
            } else {
                Logger::log().message("Issue with pong number parsing!");
            }
        } else {
            Logger::log().message("No response from server: ", httplib::to_string(res.error()));
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}

std::optional<uint64_t> parse_pong(std::string_view body) {
    constexpr std::string_view prefix = "pong=";
    if (body.size() < prefix.size() || body.substr(0, prefix.size()) != prefix) {
        return std::nullopt;
    }
    body.remove_prefix(prefix.size());
    return parser::parseNumber<uint64_t>(body);
}
