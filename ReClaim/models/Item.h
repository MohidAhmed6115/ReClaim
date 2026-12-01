#pragma once
#include <string>

enum class Status {
    PendingReceipt,
    Active,
    Recovered,
    Recovered,
    Closed
};

enum class CategoryType {
    Electronics = 1,
    Documents = 2,
    Accessories = 3,
    Bags = 4,
    Stationery = 5,
    Clothing = 6,
    Keys = 7,
    Others = 8
};

enum class ReportType {
    Lost,
    Found
};

struct Item {
    int itemID;
    std::string itemName;
    int reporterID;
    CategoryType category;
    std::string color;
    std::string brand;      // Optional
    std::string model;      // Optional
    std::string location;
    std::string incidentDate;
    std::string privateDescription;
    std::string reportDate;
    Status status;
    ReportType reportType;
};