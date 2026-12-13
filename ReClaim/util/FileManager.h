#pragma once

#include <filesystem>
#include <cstdint>
#include <cstdint>

// Strcutre Imports
#include "../structures/DynamicArray.h"
#include "../structures/Queue.h"

// Model Imports
#include "../models/User.h"
#include "../models/Item.h"
#include "../models/Category.h"
#include "../models/Claim.h"

// Passing array as reference
void loadUsers(DynamicArray<User> &arrUser); 


void saveUser(int internalID, int regNo, std::string name, std::string passwordHash,
              uint64_t salt, Role role, const std::string &contactNumber = "");


int loadLastUserInternalID();


void saveLastUserInternalID(int lastID);


void saveLastReportInternalID(int lastID);

int loadLastReportInternalID();

void saveReport(Item item);

void loadReport(Category (&categories)[8]);

void changeReportStatus(int index, int status);

int loadLastClaimInternalID();
void saveLastClaimInternalID(int lastID);

int loadClaims(DynamicArray<Claim> &claimArr, Queue<Claim> &claims);

void saveClaims(const Claim& claim);
void updateClaimStatus(int claimID, ClaimStatus status);
void markReportsRecovered(int foundReportID, int lostReportID);
