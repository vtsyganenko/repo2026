#include "httplib.h"
#include "logger.h"
#include "parser.h"

#include <csignal>
#include <atomic>
#include <thread>

std::atomic<bool> server_is_running_{true};

using ClientID = uint64_t;
using ClientPingNumber = uint64_t;
using TimePoint = std::chrono::steady_clock::time_point;

struct ClientsInfo {
    std::mutex clientMutex;
    std::unordered_map<ClientID, TimePoint> map;
    ClientID lastClientID {0};

    ClientID registerNewID() {
        std::lock_guard<std::mutex> lock(clientMutex);
        lastClientID++;
        map.insert({lastClientID, std::chrono::steady_clock::now()});
        return lastClientID;
    }

    bool isRegistered(ClientID id) {
        std::lock_guard<std::mutex> lock(clientMutex);
        auto it = map.find(id);
        if (it != map.end()) {
            it->second = std::chrono::steady_clock::now();
            return true;
        }
        return false;
    }

    std::vector<ClientID> cleanupExpired() {
        std::vector<ClientID> removed{};
        std::lock_guard<std::mutex> lock(clientMutex);
        auto now = std::chrono::steady_clock::now();
        for (auto it = map.begin(); it != map.end(); ) {
            if (now - it->second > std::chrono::seconds(3)) {
                removed.push_back(it->first);
                it = map.erase(it);
            } else {
                ++it;
            }
        }
        return removed;
    }
};

void signal_handler(int) {
    server_is_running_ = false;
}

int main(int argc, const char* argv[]) {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    httplib::Server svr;

    ClientsInfo clients;  

    svr.Post("/register", [&clients](const httplib::Request& req, httplib::Response& res) {
        ClientID id = clients.registerNewID();
        res.set_content("ClientID=" + std::to_string(id), "text/plain");
        Logger::log().message("Registered client ", id);
    });

    svr.Get("/ping", [&clients](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("id") && req.has_param("num")) {
            auto id = parser::parseNumber<ClientID>(req.get_param_value("id"));
            if (id) {
                if (!clients.isRegistered(id.value())) {
                    Logger::log().message("Ping from unauthorized client ", id.value());
                    res.status = 401; // Unauthorized
                    return;
                }
            } else {
                Logger::log().message("Error id ", req.get_param_value("id"));
                res.status = 400; // Bad Request
                res.set_content("Issue with id", "text/plain");
                return;
            }
            auto num = parser::parseNumber<ClientPingNumber>(req.get_param_value("num"));
            if (num) {
                Logger::log().message("Got ping ", num.value(), " from client ", id.value());
                res.set_content("pong=" + std::to_string(num.value()), "text/plain");
            } else {
                Logger::log().message("Error ping number ", req.get_param_value("num"));
                res.status = 400; // Bad Request
                res.set_content("Issue with ping number", "text/plain");
                return;
            }
        } else {
            Logger::log().message("Error: no id or ping number");
            res.status = 400; // Bad Request
            res.set_content("No id or ping number", "text/plain");
        }
    });

    // stopping thread
    std::thread stopper([&svr]() {
        while(server_is_running_) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        svr.stop();
    });

    // clients cleaner thread
    std::thread cleaner([&clients]() {
        while(server_is_running_) {
            auto removedClients = clients.cleanupExpired();
            for (const auto& id : removedClients) {
                Logger::log().message("Client ", id, " is removed");
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    });

    Logger::log().message("server started");
    svr.listen("localhost", 8080);

    if (cleaner.joinable()) {
        cleaner.join();
    }
    if (stopper.joinable()) {
        stopper.join();
    }
    Logger::log().message("server stopped");
    return 0;
}
