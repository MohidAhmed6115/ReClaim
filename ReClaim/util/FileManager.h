#pragma once


#include <filesystem>

#include <cstdint>

#include <cstdint>

#include "../structures/DynamicArray.h"
#include "../models/User.h"


// Passing array as reference
void loadUsers(DynamicArray<User> &arrUser); 


void saveUser(int internalID, int regNo, std::string name, std::string passwordHash, uint64_t salt, Role role);


int loadLastInternalID();


void saveLastInternalID(int lastID);
