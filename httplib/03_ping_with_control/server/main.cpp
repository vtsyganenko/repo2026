#include "httplib.h"
#include "logger.h"
#include "parser.h"

#include <csignal>
#include <atomic>
#include <thread>

std::atomic<bool> server_is_running_{true};

using ClientPingNumber = uint64_t;

void signal_handler(int) {
    server_is_running_ = false;
}

int main(int argc, const char* argv[]) {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    httplib::Server svr;

    svr.Get("/ping", [](const httplib::Request& req, httplib::Response& res) {

        if (req.has_param("number")) {
            std::string str = req.get_param_value("number");
            auto number = parser::parseNumber<ClientPingNumber>(str);
            if (number) {
                ClientPingNumber n = number.value()++;
                res.set_content("pong=" + std::to_string(n), "text/plain");
            }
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
