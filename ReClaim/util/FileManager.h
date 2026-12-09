#pragma once


#include <filesystem>

#include <cstdint>

#include <cstdint>

#include "../structures/DynamicArray.h"
#include "../models/User.h"
#include "../models/Item.h"
#include "../models/Category.h"


// Passing array as reference
void loadUsers(DynamicArray<User> &arrUser); 


void saveUser(int internalID, int regNo, std::string name, std::string passwordHash, uint64_t salt, Role role);


int loadLastUserInternalID();


void saveLastUserInternalID(int lastID);


void saveLastReportInternalID(int lastID);

int loadLastReportInternalID();

void saveReport(Item item);

void loadReport(Category (&categories)[8]);

void changeReportStatus(int index, int status);