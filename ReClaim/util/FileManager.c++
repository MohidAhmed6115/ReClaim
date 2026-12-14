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
/**
 * @brief Appends a user record to Users.txt.
 * @param internalID Internal ID assigned to the user.
 * @param regNo Registration number used to sign in.
 * @param name User's full name.
 * @param passwordHash Stored hash of the user's password.
 * @param salt Salt used to compute the password hash.
 * @param role Role assigned to the user.
 * @param contactNumber Optional phone number. An empty value is omitted.
 * @throws std::runtime_error If the file cannot be opened or written.
 */
void saveUser(int internalID, int regNo, std::string name, std::string passwordHash,
              uint64_t salt, Role role, const std::string &contactNumber)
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
            << static_cast<int>(role);

    if (!contactNumber.empty())
        outFile << "|" << contactNumber;
    outFile << '\n';

    outFile.close();
    if (!outFile)
        throw std::runtime_error("Could not save the user");
}
/**
 * @brief Reads user records from Users.txt, including contact numbers when present.
 * @param[in,out] arrUser Array to which the loaded users are appended.
 * @throws std::runtime_error If a required field is missing.
 * @throws std::invalid_argument If a numeric field cannot be converted.
 * @throws std::out_of_range If a numeric field exceeds its destination type.
 */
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

            // Older records end with the role and have no contact number.
            std::getline(ss, currentUser.contactNumber, '|');
            if (!currentUser.contactNumber.empty() && currentUser.contactNumber.back() == '\r')
                currentUser.contactNumber.pop_back();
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

/**
 * @brief Updates the report ID counter in metadata.txt.
 * @param lastID Most recently assigned report ID.
 * @throws std::runtime_error If metadata.txt cannot be opened.
 */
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

/**
 * @brief Reads the report ID counter from metadata.txt.
 * @return The saved report ID, or 0 if the entry cannot be read.
 * @throws std::invalid_argument If the saved value cannot be converted.
 * @throws std::out_of_range If the saved value exceeds the range of int.
 */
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

/**
 * @brief Updates the user ID counter in metadata.txt.
 * @param lastID Most recently assigned internal user ID.
 * @throws std::runtime_error If metadata.txt cannot be opened.
 */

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

/**
 * @brief Reads the user ID counter from metadata.txt.
 * @return The saved user ID, or 0 if the entry cannot be read.
 * @throws std::invalid_argument If the saved value cannot be converted.
 * @throws std::out_of_range If the saved value exceeds the range of int.
 */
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

/**
 * @brief Updates the claim ID counter in metadata.txt.
 * @param lastID Most recently assigned claim ID.
 * @throws std::runtime_error If metadata.txt cannot be opened or written.
 */
void saveLastClaimInternalID(int lastID)
{
    int userID = loadLastUserInternalID();
    int reportID = loadLastReportInternalID();

    std::ofstream file("../ReClaim/data/metadata.txt");
    if (!file.is_open())
        throw std::runtime_error("Error opening metadata.txt");

    file << "userInternalID=" << userID;
    file << "\nreportInternalID=" << reportID;
    file << "\nclaimInternalID=" << lastID;

    file.close();
    if (!file)
        throw std::runtime_error("Could not save the claim counter");
}
/**
 * @brief Reads the claim ID counter from metadata.txt.
 * @return The saved claim ID, or 0 if the entry cannot be read.
 * @throws std::invalid_argument If the saved value cannot be converted.
 * @throws std::out_of_range If the saved value exceeds the range of int.
 */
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
/**
 * @brief Appends a lost or found report to Reports.txt.
 * @param item Report to save.
 * @throws std::runtime_error If the file cannot be opened or written.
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

    outFile.close();
    if (!outFile)
        throw std::runtime_error("Could not save the report");
}
/**
 * @brief Loads saved reports into their category's lost or found list.
 * @param[in,out] categories Array of eight categories to populate.
 * @throws std::runtime_error If the file cannot be opened or a row has
 *                            missing fields, an invalid category, or an invalid report type.
 * @throws std::invalid_argument If a numeric field cannot be converted.
 * @throws std::out_of_range If a numeric field exceeds the range of int.
 */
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
/**
 * @brief Uses a temporary file to update the saved status of one or two reports.
 * @param firstID ID of the first report to update.
 * @param secondID ID of the second report, or 0 to update only the first.
 * @param status Numeric status value to write.
 * @throws std::runtime_error If a requested report is missing or a file operation fails.
 */

static void changeReportStatuses(int firstID, int secondID, int status)
{
    std::ifstream inFile("../ReClaim/data/Reports.txt");
    std::ofstream outFile("../ReClaim/data/Reports.tmp");
    if (!inFile.is_open() || !outFile.is_open())
        throw std::runtime_error("Error opening the reports file");

    bool foundFirst = false;
    bool foundSecond = secondID == 0;
    std::string line;
    while (std::getline(inFile, line))
    {
        if (!line.empty())
        {
            int itemID = std::stoi(line.substr(0, line.find('|')));
            if (itemID == firstID || (secondID != 0 && itemID == secondID))
            {
                line.replace(line.rfind('|') + 1, std::string::npos, std::to_string(status));
                if (itemID == firstID)
                    foundFirst = true;
                if (itemID == secondID)
                    foundSecond = true;
            }
        }
        outFile << line << '\n';
    }

    inFile.close();
    outFile.close();
    if (inFile.bad() || !outFile)
        throw std::runtime_error("Could not write the updated reports file");
    if (!foundFirst || !foundSecond)
        throw std::runtime_error("Report not found in Reports.txt");

    std::filesystem::rename("../ReClaim/data/Reports.tmp", "../ReClaim/data/Reports.txt");
}
/**
 * @brief Updates the saved status of a single report.
 * @param id ID of the report to update.
 * @param changedStatus Numeric value of the new status.
 * @throws std::runtime_error If the report is missing or a file operation fails.
 */
void changeReportStatus(int id, int changedStatus)
{
    changeReportStatuses(id, 0, changedStatus);
}
/**
 * @brief Marks the found and lost reports as Recovered in the same file update.
 * @param foundReportID ID of the found report.
 * @param lostReportID ID of the lost report.
 * @throws std::runtime_error If either report is missing or a file operation fails.
 */
void markReportsRecovered(int foundReportID, int lostReportID)
{
    changeReportStatuses(foundReportID, lostReportID, static_cast<int>(Status::Recovered));
}

/*
==========================================================================

                Claims File Functions

==========================================================================
*/
/**
 * @brief Writes one pipe-separated claim record to an open output stream.
 * @param outFile Stream to write the record to.
 * @param claim Claim to write.
 */

static void writeClaim(std::ofstream &outFile, const Claim &claim)
{
    outFile << claim.claimID << '|'
            << claim.foundReportID << '|'
            << claim.lostReportID << '|'
            << claim.claimantID << '|'
            << static_cast<int>(claim.status) << '\n';
}
/**
 * @brief Parses a saved claim record and validates its status.
 * @param line One line from Claims.txt.
 * @return The claim built from the saved fields.
 * @throws std::runtime_error If a field is missing, a number is invalid,
 *                            or the claim status is outside the valid range.
 */
static Claim readClaim(const std::string &line)
{
    std::stringstream ss(line);
    std::string claimID, foundReportID, lostReportID, claimantID, status;
    if (!std::getline(ss, claimID, '|') ||
        !std::getline(ss, foundReportID, '|') ||
        !std::getline(ss, lostReportID, '|') ||
        !std::getline(ss, claimantID, '|') ||
        !std::getline(ss, status, '|'))
        throw std::runtime_error("Incomplete row in Claims.txt");

    Claim claim;
    int statusValue;
    try
    {
        claim.claimID = std::stoi(claimID);
        claim.foundReportID = std::stoi(foundReportID);
        claim.lostReportID = std::stoi(lostReportID);
        claim.claimantID = std::stoi(claimantID);
        statusValue = std::stoi(status);
    }
    catch (const std::logic_error &)
    {
        throw std::runtime_error("Invalid number in Claims.txt");
    }

    if (statusValue < static_cast<int>(ClaimStatus::Pending) ||
        statusValue > static_cast<int>(ClaimStatus::Returned))
        throw std::runtime_error("Invalid claim status in Claims.txt");

    claim.status = static_cast<ClaimStatus>(statusValue);
    return claim;
}
/**
 * @brief Appends a claim record to Claims.txt.
 * @param claim Claim to save.
 * @throws std::runtime_error If the file cannot be opened or written.
 */
void saveClaims(const Claim &claim)
{
    std::ofstream outFile("../ReClaim/data/Claims.txt", std::ios::app);
    if (!outFile.is_open())
        throw std::runtime_error("Error opening Claims.txt");

    writeClaim(outFile, claim);
    outFile.close();
    if (!outFile)
        throw std::runtime_error("Could not save the claim");
}
/**
 * @brief Loads the claim history and queues pending claims in file order.
 * @param[in,out] claimArr Array to which all saved claims are appended.
 * @param[in,out] claims Queue to which pending claims are appended.
 * @return The highest saved claim ID, or 0 if there are no saved claims.
 * @throws std::runtime_error If the file cannot be read or a claim row is invalid.
 */
int loadClaims(DynamicArray<Claim> &claimArr, Queue<Claim> &claims)
{
    if (!std::filesystem::exists("../ReClaim/data/Claims.txt"))
        return 0;

    std::ifstream inFile("../ReClaim/data/Claims.txt");
    if (!inFile.is_open())
        throw std::runtime_error("Error opening Claims.txt");

    int lastID = 0;
    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty() || line == "\r")
            continue;

        Claim claim = readClaim(line);
        claimArr.append(claim);
        if (claim.status == ClaimStatus::Pending)
            claims.enQueue(claim);
        if (claim.claimID > lastID)
            lastID = claim.claimID;
    }

    if (inFile.bad())
        throw std::runtime_error("Could not read Claims.txt");
    return lastID;
}
/**
 * @brief Rewrites Claims.txt with the new status for an existing claim.
 * @param claimID ID of the claim to update.
 * @param status New status to save.
 * @throws std::runtime_error If the claim is missing, a row is invalid,
 *                            or a file operation fails.
 */
void updateClaimStatus(int claimID, ClaimStatus status)
{
    std::ifstream inFile("../ReClaim/data/Claims.txt");
    std::ofstream outFile("../ReClaim/data/Claims.tmp");
    if (!inFile.is_open() || !outFile.is_open())
        throw std::runtime_error("Error opening the claims file");

    bool found = false;
    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty() || line == "\r")
            continue;

        Claim claim = readClaim(line);
        if (claim.claimID == claimID)
        {
            claim.status = status;
            found = true;
        }
        writeClaim(outFile, claim);
    }

    inFile.close();
    outFile.close();
    if (inFile.bad() || !outFile)
        throw std::runtime_error("Could not write the updated claims file");
    if (!found)
        throw std::runtime_error("Claim not found in Claims.txt");

    std::filesystem::rename("../ReClaim/data/Claims.tmp", "../ReClaim/data/Claims.txt");
}
