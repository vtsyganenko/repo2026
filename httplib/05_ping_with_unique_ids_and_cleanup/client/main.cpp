#include "httplib.h"
#include "logger.h"
#include "parser.h"

#include <iostream>
#include <chrono>

using namespace std::chrono_literals;

using ClientID = uint64_t;
using ClientPingNumber = uint64_t;

std::optional<ClientID> parse_id(std::string_view body);
std::optional<ClientPingNumber> parse_pong(std::string_view body);

int main() {
    httplib::Client cli("http://localhost:8080");

    cli.set_connection_timeout(500ms);
    cli.set_read_timeout(500ms);

    ClientID clientID = 0;
    ClientPingNumber ping = 0;

    bool gotClientID = false;
    while (true) {

        // call /register
        if (!gotClientID) {
            
            if (auto res = cli.Post("/register")) {
                if (res->status == 200) {
                    auto id = parse_id(res->body);
                    if (id) {
                        Logger::log().message("Registered with id ", id.value());
                        clientID = id.value();
                        ping = 0;
                        gotClientID = true;
                    } else {
                        Logger::log().message("Issue with parsing id ");
                    }
                } else {
                    Logger::log().message("Register status ", res->status);
                }
            } else {
                Logger::log().message("No response from server: ", httplib::to_string(res.error()));
            }

        // call /ping
        } else {
            
            std::string url = "/ping?id=" + std::to_string(clientID) + "&num=" + std::to_string(ping);
            auto start = std::chrono::steady_clock::now();
            auto res = cli.Get(url);
            auto end = std::chrono::steady_clock::now();
            auto rtt = std::chrono::duration_cast
                <std::chrono::milliseconds>(end - start).count();

            if (res) {
                if (res->status == 200) {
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
                    Logger::log().message("Ping status ", res->status);
                    // Unauthorized -> need new registration
                    if (res->status == 401) {
                        gotClientID = false;
                    }
                }
            } else {
                Logger::log().message("No response from server: ", httplib::to_string(res.error()));
            }

        }

        std::this_thread::sleep_for(std::chrono::seconds(1));

    }
    return 0;
}

std::optional<ClientID> parse_id(std::string_view body) {
    constexpr std::string_view prefix = "ClientID=";
    if (body.size() < prefix.size() || body.substr(0, prefix.size()) != prefix) {
        return std::nullopt;
    }
    body.remove_prefix(prefix.size());
    return parser::parseNumber<ClientID>(body);
}

std::optional<ClientPingNumber> parse_pong(std::string_view body) {
    constexpr std::string_view prefix = "pong=";
    if (body.size() < prefix.size() || body.substr(0, prefix.size()) != prefix) {
        return std::nullopt;
    }
    body.remove_prefix(prefix.size());
    return parser::parseNumber<ClientPingNumber>(body);
}
