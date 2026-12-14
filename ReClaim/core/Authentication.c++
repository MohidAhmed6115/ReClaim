#include "./core/Authentication.h"

#include "../algorithms/BinarySearch.h"
#include "../util/FileManager.h"
#include "../models/User.h"
#include "../models/RegNoIndex.h"
/**
 * @brief Removes phone number formatting while preserving leading zeros
 *        and an optional leading plus sign.
 * @param contactNumber Optional phone number entered by the user.
 * @return The normalized phone number or an empty string if no number was supplied.
 * @throws std::runtime_error If the number contains unsupported characters
 *                            or has fewer than 7 or more than 15 digits.
 */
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
/**
 * @brief Increments the in-memory user ID counter.
 * @return The newly assigned internal user ID.
 */
int Authentication::generateInternalID()
{
    return ++lastInternalID;
}
/**
 * @brief Appends each loaded user's registration number and internal ID
 *        to the registration index.
 * @pre The registration index is empty.
 */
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
/**
 * @brief Checks whether a salt is unused by existing accounts.
 * @param salt Candidate salt to check.
 * @return true if no existing user has this salt.
 */
bool Authentication::isSaltUnique(uint64_t salt)
{
    for (int i = 0; i < pArrUser.getSize(); i++)
    {
        if (pArrUser[i].salt == salt)
            return false;
    }

    return true;
}
/**
 * @brief Validates and saves a new account, then updates both user arrays.
 * @param regNo Registration number used for sign-in.
 * @param name User's full name.
 * @param password Plain-text password to validate and hash.
 * @param role Role assigned to the new account.
 * @param contactNumber Optional phone number to validate and store.
 * @throws emptyField If the name is empty.
 * @throws WeakPassword If the password fails validation.
 * @throws alreadyExists If the registration number is already registered.
 * @throws std::runtime_error If the contact number is invalid or saving fails.
 */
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
/**
 * @brief Verifies the user's credentials and starts a session.
 * @param regNo Registration number entered at sign-in.
 * @param password Password entered at sign-in.
 * @return true if sign-in succeeds, or false if a session already exists
 *         or the credentials fail verification.
 * @throws std::runtime_error If the registration index refers to a missing user.
 */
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
/** @brief Ends the current session and resets the user ID and role. */
void Authentication::logoutUser()
{
    isLoggedIn = false;
    currentRole = Role::None;
    currentUserID = -1;
}
/**
 * @brief Checks whether a session is active.
 * @return true if a user is signed in.
 */

bool Authentication::isUserLoggedIn() const
{
    return isLoggedIn;
}
/**
 * @brief Retrieves the signed-in user's internal ID.
 * @return The internal user ID, or -1 when signed out.
 */
int Authentication::getCurrentUserID() const
{
    return currentUserID;
}
/**
 * @brief Looks up a user's contact number for a signed-in department user.
 * @param internalID Internal ID of the user whose number is requested.
 * @return The contact number, or an empty string if access is denied,
 *         the user is missing, or no number is stored.
 */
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
/**
 * @brief Retrieves the role of the current session.
 * @return The signed-in user's role, or Role::None when signed out.
 */
Role Authentication::getCurrentRole() const
{
    return currentRole;
}
