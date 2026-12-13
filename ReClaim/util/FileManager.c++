#include <string>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <filesystem>

// Header File Import
#include "FileManager.h"

// Model Imoprts
#include "./models/Item.h"
#include "../models/Category.h"

// Structure Imports
#include "../structures/SinglyLinkedList.h"

// Core Imports
#include "../core/ItemManager.h"

/*
==========================================================================

                Users Saving Functions

==========================================================================
*/

void saveUser(int internalID, int regNo, std::string name, std::string passwordHash, uint64_t salt, Role role)
{
    // For Saving users to the txt file
    std::ofstream outFile("../ReClaim/data/Users.txt", std::ios::app);

    if (!outFile.is_open())
    {
        throw std::runtime_error("Error Opening File");
    }

    outFile << internalID << "|"
            << regNo << "|"
            << name << "|"
            << passwordHash << "|"
            << salt << "|"
            << static_cast<int>(role) << "\n";

    outFile.close();
}

void loadUsers(DynamicArray<User> &arrUser)
{
    // For Loading users from the txt file

    std::ifstream inFile("../ReClaim/data/Users.txt");

    std::string line;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);
        std::string internalID, name, passwordHash, regNo, role, salt;

        std::getline(ss, internalID, '|');
        std::getline(ss, regNo, '|');
        std::getline(ss, name, '|');
        std::getline(ss, passwordHash, '|');
        std::getline(ss, salt, '|');
        std::getline(ss, role, '|');

        User currentUser;

        if (!internalID.empty() && !name.empty() && !passwordHash.empty() && !regNo.empty() && !role.empty() && !salt.empty())
        {

            currentUser.internalID = std::stoi(internalID);
            currentUser.name = name;
            currentUser.passwordHash = passwordHash;
            currentUser.regNo = std::stoi(regNo);
            currentUser.role = static_cast<Role>(std::stoi(role));
            currentUser.salt = std::stoull(salt);
        }
        else
        {
            throw std::runtime_error("Problem with the data");
        }

        arrUser.append(currentUser);
    }

    inFile.close();
}

/*
==========================================================================

                MetaData File Functions

==========================================================================
*/

// Saving last report Internal ID
void saveLastReportInternalID(int lastID)
{

    std::fstream file("../ReClaim/data/metadata.txt");

    if (!file.is_open())
        throw std::runtime_error("Error Opening the file");

    int userID = loadLastUserInternalID();
    int claimID = loadLastClaimInternalID();

    file << "userInternalID=" << userID;
    file << "\nreportInternalID=" << lastID;
    file << "\nclaimInternalID=" << claimID;
}

// Loading last report Internal ID
int loadLastReportInternalID()
{

    std::ifstream inFile("../ReClaim/data/metadata.txt");

    std::string line;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);
        std::string internalID;
        std::string txt = "reportInternalID";
        std::string txtID;
        std::getline(ss, txtID, '=');

        if (txtID == txt)
        {
            std::getline(ss, internalID, '=');

            return std::stoi(internalID);
        }
    }

    return 0;
}

// Saving last User Internal ID
void saveLastUserInternalID(int lastID)
{
    // saving last id to the txt file
    std::fstream file("../ReClaim/data/metadata.txt");

    if (!file.is_open())
        throw std::runtime_error("Error Opening the file");

    int reportID = loadLastReportInternalID();
    int claimID = loadLastClaimInternalID();

    file << "userInternalID=" << lastID;
    file << "\nreportInternalID=" << reportID;
    file << "\nclaimInternalID=" << claimID;
}

// Loading last User Internal ID
int loadLastUserInternalID()
{
    // getting last id from the txt file
    std::ifstream inFile("../ReClaim/data/metadata.txt");

    std::string line;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);
        std::string internalID;
        std::string txt = "userInternalID";
        std::string txtID;
        std::getline(ss, txtID, '=');

        if (txtID == txt)
        {
            std::getline(ss, internalID, '=');

            return std::stoi(internalID);
        }
    }

    return 0;
}

// Saving last Claim Internal ID
void saveLastClaimInternalID(int lastID)
{
    std::fstream file("../ReClaim/data/metadata.txt");

    if (!file.is_open())
        throw std::runtime_error("Error Opening the file");

    int userID = loadLastUserInternalID();
    int reportID = loadLastReportInternalID();

    file << "userInternalID=" << userID;
    file << "\nreportInternalID=" << reportID;
    file << "\nclaimInternalID=" << lastID;
}

int loadLastClaimInternalID() {
    
    std::ifstream inFile("../ReClaim/data/metadata.txt");

    std::string line;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);
        std::string internalID;
        std::string txt = "claimInternalID";
        std::string txtID;
        std::getline(ss, txtID, '=');

        if (txtID == txt)
        {
            std::getline(ss, internalID, '=');

            return std::stoi(internalID);
        }
    }

    return 0;
}

/*
==========================================================================

                Report File Functions

==========================================================================
*/

void saveReport(Item item)
{

    std::ofstream outFile("../ReClaim/data/Reports.txt", std::ios::app);

    if (!outFile.is_open())
        throw std::runtime_error("Error Opening File");

    outFile << item.itemID << '|'
            << item.itemName << '|'
            << item.color << '|'
            << item.location << '|'
            << static_cast<int>(item.category) << '|'
            << item.brand << '|'
            << item.model << '|'
            << item.privateDescription << '|'
            << item.reporterID << '|'
            << item.reportDate << '|'
            << item.incidentDate << '|'
            << static_cast<int>(item.reportType) << '|'
            << static_cast<int>(item.status) << '\n';
}

void loadReport(Category (&categories)[8])
{

    std::ifstream inFile("../ReClaim/data/Reports.txt", std::ios::app);

    if (!inFile.is_open())
        throw std::runtime_error("Error Opening File");

    std::string line;

    Item item;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);

        std::string itemID, itemName, color, location, categoryType, brand, model, privateDescription, reporterID, reportDate, incidentDate, reportType, status;

        std::getline(ss, itemID, '|');
        std::getline(ss, itemName, '|');
        std::getline(ss, color, '|');
        std::getline(ss, location, '|');
        std::getline(ss, categoryType, '|');
        std::getline(ss, brand, '|');
        std::getline(ss, model, '|');
        std::getline(ss, privateDescription, '|');
        std::getline(ss, reporterID, '|');
        std::getline(ss, reportDate, '|');
        std::getline(ss, incidentDate, '|');
        std::getline(ss, reportType, '|');
        std::getline(ss, status, '|');

        if (!itemID.empty() &&
            !itemName.empty() &&
            !color.empty() &&
            !location.empty() &&
            !categoryType.empty() &&
            !privateDescription.empty() &&
            !reporterID.empty() &&
            !reportDate.empty() &&
            !incidentDate.empty() &&
            !reportType.empty() &&
            !status.empty())
        {
            item.itemID = std::stoi(itemID);
            item.itemName = itemName;
            item.color = color;
            item.location = location;
            item.category = static_cast<CategoryType>(std::stoi(categoryType));
            item.brand = brand;
            item.model = model;
            item.privateDescription = privateDescription;
            item.reporterID = std::stoi(reporterID);
            item.reportDate = reportDate;
            item.incidentDate = incidentDate;
            item.reportType = static_cast<ReportType>(std::stoi(reportType));
            item.status = static_cast<Status>(std::stoi(status));
        }
        else
            throw std::runtime_error("Problem With data");

        const int categoryNumber = static_cast<int>(item.category);

        if (categoryNumber < 1 || categoryNumber > 8)
        {
            throw std::runtime_error("Problem With Category");
        }

        Category &category = categories[categoryNumber - 1];

        if (item.reportType == ReportType::Found)
        {
            category.foundItems.append(item);
        }
        else if (item.reportType == ReportType::Lost)
        {
            category.lostItems.append(item);
        }
        else
        {
            throw std::runtime_error("Invalid Report Type");
        }
    }
}

void changeReportStatus(int id, int changedStatus)
{

    // Retrieving data
    std::ifstream inFile("../ReClaim/data/Reports.txt");
    // Saving data
    std::ofstream outFile("../ReClaim/data/temp.txt");

    if (!outFile.is_open() || !inFile.is_open())
        throw std::runtime_error("Error Opening File");

    std::string line;

    while (getline(inFile, line))
    {

        std::string itemID, status;

        int firstDeli = line.find('|');
        itemID = line.substr(0, firstDeli);

        if (id == std::stoi(itemID))
        {

            int lastDeli = line.rfind('|');
            line.replace(lastDeli + 1, std::string::npos, std::to_string(changedStatus));

            outFile << line << '\n';
        }
        else
            outFile << line << '\n';
    }

    inFile.close();
    outFile.close();

    if (!outFile)
        throw std::runtime_error("Could not write the updated reports file");

    std::filesystem::rename("../ReClaim/data/temp.txt",
                            "../ReClaim/data/Reports.txt");
}

/*
==========================================================================

                Claims File Functions

==========================================================================
*/

void saveClaims(const Claim &claim)
{
    std::ofstream outFile("../ReClaim/data/Reports.txt", std::ios::app);

    if (!outFile.is_open())
        throw std::runtime_error("Error Opening the file");

    outFile << claim.claimID << '|'
            << claim.claimantID << '|'
            << claim.foundReportID << '|'
            << claim.lostReportID << '|'
            << static_cast<int>(claim.status);
}

void loadClaims(Queue<Claim> claims)
{
    std::ifstream inFile("../ReClaim/data/Reports.txt", std::ios::app);

    if (!inFile.is_open())
        throw std::runtime_error("Error Opening the File");

    std::string line;

    Claim claim;

    while (std::getline(inFile, line))
    {
        std::stringstream ss(line);

        std::string claimID, foundReportID, lostReportID, claimantID, status;
        std::getline(ss, claimID, '|');
        std::getline(ss, foundReportID, '|');
        std::getline(ss, lostReportID, '|');
        std::getline(ss, claimantID, '|');
        std::getline(ss, status, '|');

        if (claimID.empty() || foundReportID.empty() || lostReportID.empty() || claimantID.empty() || status.empty())
            throw std::runtime_error("Problem With data");

        claim.claimID = std::stoi(claimID);
        claim.foundReportID = std::stoi(foundReportID);
        claim.lostReportID = std::stoi(lostReportID);
        claim.claimantID = std::stoi(claimantID);
        claim.status = static_cast<ClaimStatus>(std::stoi(status));

        claims.enQueue(claim);
    }
}