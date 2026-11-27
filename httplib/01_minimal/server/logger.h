#ifndef LOGGER_H
#define LOGGER_H

#include <string_view>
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

    void message(std::string_view msg);

private:
    Logger(){}
    ~Logger(){}
    std::string currentTimestamp();

    std::mutex coutMutex_;
};

#endif // LOGGER_H
