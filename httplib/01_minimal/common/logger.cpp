#include "logger.h"

#include <chrono>
#include <ctime>
#include <cstdio>
#include <iostream>

void Logger::message(std::string_view msg) {
    auto timestamp = currentTimestamp();
    std::lock_guard<std::mutex> lock(coutMutex_);
    std::cout << "[" << timestamp << "] " << msg << "\n";
}

std::string Logger::currentTimestamp() {
    // get time_point from 1970
    auto now = std::chrono::system_clock::now();

    // ms
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    // to timestamp
    std::time_t timestamp = std::chrono::system_clock::to_time_t(now);
    
    // to structure with calendar
    std::tm time_buf;
    #ifdef _WIN32
        localtime_s(&time_buf, &timestamp);
    #else
        localtime_r(&timestamp, &time_buf);
    #endif

    char buffer[24];
    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &time_buf)) {
        char result[32];
        std::snprintf(result, sizeof(result), "%s.%03lld", buffer, static_cast<long long>(ms.count()));
        return std::string(result);       
    }
    return "";
}
