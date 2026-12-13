#include "./core/Authentication.h"

#include "../algorithms/BinarySearch.h"
#include "../util/FileManager.h"
#include "../models/User.h"
#include "../models/RegNoIndex.h"

static std::string normalizeContactNumber(const std::string &contactNumber)
{
    if (contactNumber.empty())
        return "";

    const char *message = "Enter a phone number with 7 to 15 digits or leave it blank.";
    std::string number;
    int digits = 0;

    for (char character : contactNumber)
    {
        if (character >= '0' && character <= '9')
        {
            number += character;
            digits++;
        }
        else if (character == '+' && number.empty())
            number += character;
        else if (character != ' ' && character != '-' && character != '(' && character != ')')
            throw std::runtime_error(message);
    }

    if (digits < 7 || digits > 15)
        throw std::runtime_error(message);

    return number;
}

int Authentication::generateInternalID()
{
    return ++lastInternalID;
}

void Authentication::buildRegNoIndex()
{
    for (int i = 0; i < pArrUser.getSize(); i++)
    {
        RegNoIndex reg;

        reg.internalID = pArrUser[i].internalID;
        reg.regNo = pArrUser[i].regNo;

        sArrUser.append(reg);
    }
}

bool Authentication::isSaltUnique(uint64_t salt)
{
    for (int i = 0; i < pArrUser.getSize(); i++)
    {
        if (pArrUser[i].salt == salt)
            return false;
    }

    return true;
}
void Authentication::registerUser(int regNo, std::string name,
                  std::string password, Role role, const std::string &contactNumber)
{

    if (name.empty())
        throw emptyField("Name can't be empty");

    if (!checkPassword(password))
        throw WeakPassword("Weak Password");

    if (binarySearch(sArrUser, regNo) != -1)
        throw alreadyExists("RegNo already exists");

    const std::string number = normalizeContactNumber(contactNumber);

    uint64_t salt;

    do
    {
        salt = generateSalt();
    } while (!isSaltUnique(salt));

    User newUser{};

    newUser.regNo = regNo;
    newUser.name = name;
    newUser.role = role;
    newUser.contactNumber = number;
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
        newUser.role,
        newUser.contactNumber);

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

bool Authentication::loginUser(int regNo, std::string password)
{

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

    if (isVerified)
    {
        isLoggedIn = true;
        currentUserID = internalID;
        currentRole = pArrUser[foundIndex].role;
    }

    return isVerified;
}

void Authentication::logoutUser()
{
    isLoggedIn = false;
    currentRole = Role::None;
    currentUserID = -1;
}

bool Authentication::isUserLoggedIn() const
{
    return isLoggedIn;
}

int Authentication::getCurrentUserID() const
{
    return currentUserID;
}

std::string Authentication::getDepartmentContactNumber(int internalID)
{
    if (!isLoggedIn || currentRole != Role::Department)
        return "";

    try
    {
        int index = binarySearch(pArrUser, internalID);
        return pArrUser[index].contactNumber;
    }
    catch (const std::runtime_error &)
    {
        // A saved claim can refer to a user record that has since been removed.
        return "";
    }
}

Role Authentication::getCurrentRole() const
{
    return currentRole;
}
