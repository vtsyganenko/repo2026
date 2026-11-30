#include "parser.h"
#include "logger.h"

#include <charconv>
#include <system_error>

namespace parser {

template <typename T>
std::optional<T> parseNumber(std::string_view str) noexcept {
    if (str.empty()) { return std::nullopt; }
    T value{0};
    auto [ptr, err] = std::from_chars(str.data(), str.data() + str.size(), value);
    if (err == std::errc() && ptr == str.data() + str.size()) {
        return value;
    } else {
        std::string reason = (err != std::errc()) ? std::make_error_code(err).message() 
            : "trailing characters";
        std::string errorMessage = "Issue while parsing [";
        errorMessage += str;
        errorMessage += "] is ";
        errorMessage += reason;
        Logger::log().message(errorMessage);
        return std::nullopt;
    }
}

// instance needed types
template std::optional<uint64_t> parser::parseNumber<uint64_t>(std::string_view) noexcept;

}