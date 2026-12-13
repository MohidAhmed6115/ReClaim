#pragma once

#include <string>
#include <cstdint>

enum class Role {
    Department = 0,
    Student = 1,
    None = -1
};

struct User {
    int internalID;
    int regNo;
    std::string name;
    std::string passwordHash;
    Role role;
    uint64_t salt;
    std::string contactNumber;
};
