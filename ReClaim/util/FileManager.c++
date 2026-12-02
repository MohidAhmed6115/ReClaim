#include <string>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include "FileManager.h"
#include "./models/Item.h"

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
    

    std::fstream file("../ReClaim/dadta/metadata.txt", std::ios::app);
    
    if (!file.is_open())
    throw std::runtime_error("Error Opening the file");
    
    file << "\nreportInternalID==" << lastID;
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
        std::string txt = "userInternalID";
        std::string txtID;
        std::getline(ss, txtID, '=');
        
        if (txtID == txt)
        {
            std::getline(ss, internalID, '=');
            
            return std::stoi(internalID);
        }
    }
}

// Saving last User Internal ID
void saveLastUserInternalID(int lastID)
{
    // saving last id to the txt file
    std::fstream file("../ReClaim/data/metadata.txt", std::ios::app);

    if (!file.is_open())
        throw std::runtime_error("Error Opening the file");

    file << "userInternalID==" << lastID;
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
}

/*
==========================================================================

                Report File Functions

==========================================================================
*/

void saveReport(Item item){

    std::ofstream outFile("../ReClaim/data/Reports.txt", std::ios::app);

    if (!outFile.is_open())
        throw std::runtime_error("Error Opening File");

    outFile <<  item.itemID                         <<  '|'
            <<  item.itemName                       <<  '|'
            <<  item.color                          <<  '|'
            <<  item.location                       <<  '|'
            <<  static_cast<int>(item.category)     <<  '|'
            <<  item.brand                          <<  '|'
            <<  item.model                          <<  '|'
            <<  item.location                       <<  '|'
            <<  item.privateDescription             <<  '|'
            <<  item.reporterID                     <<  '|'
            <<  item.reportDate                     <<  '|'
            <<  static_cast<int>(item.reportType)   <<  '|'
            <<  static_cast<int>(item.status);

}