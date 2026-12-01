#ifndef DATA_H
#define DATA_H

#include "json.hpp"

#include <cstdint>
#include <string>

using ContactID = uint64_t;

struct Contact {
    std::string firstName;
    std::string lastName;
    std::string phone;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Contact, firstName, lastName, phone)

#endif // DATA_H
