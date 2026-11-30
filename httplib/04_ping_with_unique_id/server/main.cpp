#include "httplib.h"
#include "logger.h"
#include "parser.h"

#include <csignal>
#include <atomic>
#include <thread>

std::atomic<bool> server_is_running_{true};

using ClientID = uint64_t;
using ClientPingNumber = uint64_t;

struct ClientsInfo {
    std::mutex clientMutex;
    std::unordered_set<ClientID> set;
    ClientID lastClientID {0};

    ClientID registerNewID() {
        std::lock_guard<std::mutex> lock(clientMutex);
        lastClientID++;
        set.insert(lastClientID);
        return lastClientID;
    }

    bool isRegistered(ClientID id) {
        std::lock_guard<std::mutex> lock(clientMutex);
        return set.find(id) != set.end();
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

    Logger::log().message("server started");
    svr.listen("localhost", 8080);

    if (stopper.joinable()) {
        stopper.join();
    }
    Logger::log().message("server stopped");
    return 0;
}
