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

    int lastReportInternalID, lastClaimInternalID;

    int generateLastReportInternalID();
    int generateLastClaimInternalID();


    void buildReportIndex();

public:
    Category catArr[8];

    ItemManager() : lastReportInternalID(loadLastReportInternalID()), lastClaimInternalID(loadLastClaimInternalID())
    {
        loadReport(catArr);
        loadClaims(claims);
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

    void createClaim(int foundReportID, int lostReportID);

};
