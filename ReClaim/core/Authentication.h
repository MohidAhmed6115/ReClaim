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

    int generateInternalID();

    void buildRegNoIndex();

    bool isSaltUnique(uint64_t salt);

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
                      std::string password, Role role, const std::string &contactNumber = "");

    bool loginUser(int regNo, std::string password);

    void logoutUser();

    bool isUserLoggedIn() const;

    int getCurrentUserID() const;

    std::string getDepartmentContactNumber(int internalID);

    Role getCurrentRole() const;
};
