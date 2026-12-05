#pragma once
#include <ctime>
#include "../structures/SinglyLinkedList.h"
#include "../models/Item.h"
#include "../models/Category.h"
#include "../util/FileManager.h"
#include "Authentication.h"



class ItemManager {
private:
    Category catArr[8];
    Authentication auth;

    int lastInternalID;

    int generateLastInternalID () {
        return ++lastInternalID;
    }

public:
    
    ItemManager () : lastInternalID(loadLastReportInternalID()) {
        loadReport();
    }

    void submitReport(Item item) {
    item.itemID = generateLastInternalID();

    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    char currentDate[11];
    std::strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", localTime);
    item.reportDate = currentDate;

    if (auth.isUserLoggedIn()) {
        item.reporterID = auth.getCurrentUserID();
    }

    saveLastReportInternalID(item.itemID);
    saveReport(item);


    if ()

}
    

};