#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <mutex>

class Logger {
public:
    static Logger& log() {
        static Logger instance;
        return instance;
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    template <typename... Args>
    // takes parameted pack by their universal reference
    void message(Args&&... args) {
        std::lock_guard<std::mutex> lock(coutMutex_);
        std::cout << '[' << currentTimestamp() << "] ";
        // binary left fold (c++17)
        // unfold it for every argument
        (std::cout << ... << std::forward<Args>(args));
        std::cout << '\n';
    }

private:
    Logger(){}
    ~Logger(){}
    std::string currentTimestamp();

    std::mutex coutMutex_;
};

#endif // LOGGER_H
