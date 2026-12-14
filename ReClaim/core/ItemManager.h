#pragma once
#include <ctime>

// Structures Imports
#include "../structures/DoubleLinkedList.h"
#include "../structures/BinarySearchTree.h"
#include "../structures/Queue.h"

// Model Imports
#include "../models/Item.h"
#include "../models/Category.h"
#include "../models/Claim.h"

// Util Imports
#include "../util/FileManager.h"

// Core Imports
#include "Authentication.h"

struct MatchResult
{
    int reportID;
    double matchPercent;
};

class ItemManager
{
private:
    Authentication auth;
    DoubleLinkedList<Item> DList;
    DoubleNode<Item> *current = nullptr;
    BinaryTree<Item> binaryTree;
    Queue<Claim> claims;
    DynamicArray<Claim> claimArr;

    int lastReportInternalID, lastClaimInternalID;

    int generateLastReportInternalID();
    int generateLastClaimInternalID();


    void buildReportIndex();
    int findClaimIndex(int claimID) const;
    bool hasOpenClaim(int foundReportID, int lostReportID) const;

public:
    Category catArr[8];

    ItemManager() : lastReportInternalID(loadLastReportInternalID()), lastClaimInternalID(loadLastClaimInternalID())
    {
        loadReport(catArr);
        int lastSavedClaimID = loadClaims(claimArr, claims);
        if (lastSavedClaimID > lastClaimInternalID)
            lastClaimInternalID = lastSavedClaimID;
        buildReportIndex();
    }

    bool hasCurrentReport() const;

    void setCurrent();

    void submitReport(Item item);

    void buildMyReports(int userID);

    Item getCurrentReport() const;

    void next();

    void prev();

    Item findReports(int itemID, CategoryType category, ReportType reportType);

    void changeStatus(int itemID, CategoryType category, Status status);
    void clearMyReports();

    void findPotentialMatches(int foundReportID, DynamicArray<MatchResult> &matches);

    bool createClaim(int foundReportID, int lostReportID);
    bool getNextPendingClaim(Claim &claim);
    bool reviewClaim(int claimID, bool approved);
    void getApprovedClaims(DynamicArray<Claim> &approvedClaims) const;
    void getClaimsByStatus(ClaimStatus status, DynamicArray<Claim> &matchingClaims) const;
    bool getClaimReports(const Claim &claim, Item &found, Item &lost);
    bool confirmReturn(int claimID);
};
