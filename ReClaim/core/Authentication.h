#pragma once

#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdint>

// Model Imports
#include "../models/User.h"
#include "../models/RegNoIndex.h"

// Utility Imports
#include "../util/password.h"
#include "../util/FileManager.h"

// Structures Imports
#include "../structures/DynamicArray.h"

// Algorithms Imports
#include "../algorithms/BinarySearch.h"
#include "../algorithms/SelectionSort.h"


class WeakPassword: public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class emptyField: public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class alreadyExists: public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};


class Authentication {
private:
    int lastInternalID;

    bool isLoggedIn;
    int currentUserID;
    Role currentRole;

    DynamicArray<User> pArrUser;
    DynamicArray<RegNoIndex> sArrUser;

    int generateInternalID() {
        return ++lastInternalID;
    }

    void buildRegNoIndex() {
        for (int i = 0; i < pArrUser.getSize(); i++) {
            RegNoIndex reg;

            reg.internalID = pArrUser[i].internalID;
            reg.regNo = pArrUser[i].regNo;

            sArrUser.append(reg);
        }
    }

    bool isSaltUnique(uint64_t salt) {
        for (int i = 0; i < pArrUser.getSize(); i++) {
            if (pArrUser[i].salt == salt)
                return false;
        }

        return true;
    }

public:

    Authentication() {
        isLoggedIn = false;
        currentUserID = -1;
        currentRole = Role::None;

        lastInternalID = loadLastUserInternalID();

        loadUsers(pArrUser);

        buildRegNoIndex();

        selectionSort(sArrUser);

        // Check metadata consistency
        for (int i = 0; i < pArrUser.getSize(); i++) {
            if (pArrUser[i].internalID > lastInternalID)
                throw std::runtime_error("Invalid metadata counter");
        }
    }

    void registerUser(int regNo, std::string name,
                      std::string password, Role role) {

        if (name.empty())
            throw emptyField("Name can't be empty");

        if (!checkPassword(password))
            throw WeakPassword("Weak Password");

        if (binarySearch(sArrUser, regNo) != -1)
            throw alreadyExists("RegNo already exists");

        uint64_t salt;

        do {
            salt = generateSalt();
        } while (!isSaltUnique(salt));

        User newUser{};

        newUser.regNo = regNo;
        newUser.name = name;
        newUser.role = role;
        newUser.salt = salt;
        newUser.passwordHash = hashing(password, salt);
        newUser.internalID = generateInternalID();

        // Saving the last generated internal ID
        saveLastUserInternalID(lastInternalID);

        // Saving the user record
        saveUser(
            newUser.internalID,
            newUser.regNo,
            newUser.name,
            newUser.passwordHash,
            newUser.salt,
            newUser.role
        );

        // Updating primary array
        pArrUser.append(newUser);

        // Updating secondary array
        RegNoIndex reg;

        reg.internalID = newUser.internalID;
        reg.regNo = newUser.regNo;

        sArrUser.append(reg);

        // Temporary until sorted insertion is implemented
        selectionSort(sArrUser);
    }

    bool loginUser(int regNo, std::string password) {

        if (isLoggedIn)
            return false;

        int internalID = binarySearch(sArrUser, regNo);

        if (internalID == -1)
            return false;

        int foundIndex = binarySearch(pArrUser, internalID);

        std::string foundHash =
            pArrUser[foundIndex].passwordHash;

        uint64_t salt =
            pArrUser[foundIndex].salt;

        bool isVerified =
            verifyPassword(password, salt, foundHash);

        if (isVerified) {
            isLoggedIn = true;
            currentUserID = internalID;
            currentRole = pArrUser[foundIndex].role;
        }

        return isVerified;
    }

    void logoutUser() {
        isLoggedIn = false;
        currentRole = Role::None;
        currentUserID = -1;
    }

    bool isUserLoggedIn() const {
        return isLoggedIn;
    }

    int getCurrentUserID() const {
        return currentUserID;
    }

    Role getCurrentRole() const {
        return currentRole;
    }
};