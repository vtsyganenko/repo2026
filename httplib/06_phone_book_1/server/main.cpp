#include "httplib.h"
#include "json.hpp"

#include "data.h"
#include "logger.h"

#include <csignal>
#include <atomic>
#include <thread>

std::atomic<bool> server_is_running_{true};

struct ContactBook {
    std::mutex mutex;
    ContactID lastID {0};
    std::unordered_map<ContactID, Contact> book;

    ContactID add(const Contact& contact) {
        std::lock_guard<std::mutex> lock(mutex);
        lastID++;
        book.insert({lastID, contact});
        return lastID;
    }
};

void signal_handler(int) {
    server_is_running_ = false;
}

int main(int argc, const char* argv[]) {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    httplib::Server svr;

    ContactBook contacts;

    svr.Post("/contacts", [&contacts](const httplib::Request& req, httplib::Response& res) {
        auto data = nlohmann::json::parse(req.body);
        Logger::log().message(data);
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
