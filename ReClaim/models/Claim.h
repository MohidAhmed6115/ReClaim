#pragma once

#include  "./models/Item.h"

enum class ClaimStatus {
    Pending,
    Approved,
    Rejected,
    Returned
};

struct Claim {
    int claimID,foundReportID,lostReportID,claimantID;
    ClaimStatus status;
};