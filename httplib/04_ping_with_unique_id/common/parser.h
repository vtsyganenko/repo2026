#ifndef PARSER_H
#define PARSER_H

#include <optional>
#include <cstdint>
#include <string_view>

namespace parser {

    template <typename T>
    std::optional<T> parseNumber(std::string_view str) noexcept;

}

#endif // PARSER_H
