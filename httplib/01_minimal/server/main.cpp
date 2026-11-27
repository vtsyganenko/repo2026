#include "httplib.h"
#include "logger.h"

#include <csignal>
#include <atomic>
#include <thread>

std::atomic<bool> server_is_running{true};

void signal_handler(int) {
    server_is_running = false;
}

int main(int argc, const char* argv[]) {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    httplib::Server svr;

    svr.Get("/hi", [](const httplib::Request& req, httplib::Response& res) {

        Logger::log().message("Got request from client!");

        res.set_content("Hello World!", "text/plain");
    });

    // stopping thread
    std::thread stopper([&svr]() {
        while(server_is_running) {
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
