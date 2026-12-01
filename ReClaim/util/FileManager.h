#pragma once
#include <string>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <cstdint>
#include <sstream>
#include <cstdint>
#include <iostream>
#include "../structures/DynamicArray.h"
#include "../models/User.h"


// Passing array as reference
void loadUsers(DynamicArray<User> &arrUser) {
    // For Loading users from the txt file
    
    std::ifstream inFile("./data/Users.txt");

    std::string line;


    
    while (std::getline(inFile,line)) {
        std::stringstream ss(line);
        std::string internalID, name, passwordHash, regNo, role, salt;
        
        std::getline(ss, internalID, '|');
        std::getline(ss, regNo, '|');
        std::getline(ss, name, '|');
        std::getline(ss, passwordHash, '|');
        std::getline(ss, salt, '|');
        std::getline(ss, role, '|');
        
        User currentUser;

        if (!internalID.empty() && !name.empty() && !passwordHash.empty() && !regNo.empty() && !role.empty() && !salt.empty()){

            
            currentUser.internalID = std::stoi(internalID);
            currentUser.name = name;
            currentUser.passwordHash = passwordHash;
            currentUser.regNo = std::stoi(regNo);
            currentUser.role = static_cast<Role>(std::stoi(role));
            currentUser.salt = std::stoull(salt);
        }else{
            throw std::runtime_error("Problem with the data");
        }

        arrUser.append(currentUser);

    }

    inFile.close();
    

}

void saveUser(int internalID, int regNo, std::string name, std::string passwordHash, uint64_t salt, Role role) {
    // For Saving users to the txt file
    std::ofstream outFile("./data/Users.txt", std::ios::app);

    if (!outFile.is_open()) {
        throw std::runtime_error("Error Opening File");
    }

    outFile << internalID               <<"|"
            << regNo                    <<"|"
            << name                     <<"|"
            << passwordHash             <<"|"
            << salt                     <<"|"
            << static_cast<int>(role)   <<"\n";

    outFile.close();

}

int loadLastInternalID() {
    // getting last id from the txt file
    std::fstream file("./data/metadata.txt");

    if (!std::filesystem::exists("./data/metadata.txt"))
        return 0;
    
    int lastID;

    if (!(file >> lastID))
        throw std::runtime_error("Invalid metadata file");

    return lastID;

}

void saveLastInternalID(int lastID) {
    // saving last id to the txt file
    std::fstream file("./data/metadata.txt");

    if (!file.is_open())
        throw std::runtime_error("Error Opening the file");
    
    file << lastID;

}