#pragma once
#include  "./models/Item.h"

struct Claim {
    int claimID,foundReportID,lostReportID,claimantID;
    Status status;
};