#pragma once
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
    
    ItemManager () : lastInternalID(loadLastReportInternalID()) {}


    void findReport() {
        
    }
    
    void removeReport() {
        
    }

    void submitReport(Item item){

        item.itemID = lastInternalID;

        if (auth.isUserLoggedIn())
            item.reporterID = auth.getCurrentUserID();

        saveLastReportInternalID(lastInternalID);

        saveReport(item);

    }
    

};