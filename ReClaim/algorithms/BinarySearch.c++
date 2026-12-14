#include "BinarySearch.h"

/**
 * @brief Finds a user's position in the primary array by internal ID.
 * @param pArrUser Array of user records.
 * @param key Internal user ID to find.
 * @pre pArrUser is sorted by internal ID in ascending order.
 * @return The zero-based index of the matching user.
 * @throws std::runtime_error If the internal ID is absent.
 */

int binarySearch(DynamicArray<User> &pArrUser, int key)
{
    int mid, low, high;
    low = 0;
    high = pArrUser.getSize() - 1;
    while (low <= high)
    {
        mid = (low + high) / 2;

        if (pArrUser[mid].internalID == key){
            return mid;
        }

        else if (pArrUser[mid].internalID < key)
            low = mid + 1;

        else
            high = mid - 1;
    }

    throw std::runtime_error("Internal ID not Found");

}
/**
 * @brief Finds the internal user ID for a registration number.
 * @param sArrUser Array of registration numbers and their corresponding internal IDs.
 * @param key Registration number to find.
 * @pre sArrUser is sorted by registration number in ascending order.
 * @return The matching internal user ID, or -1 if the registration number is absent.
 */
int binarySearch(DynamicArray<RegNoIndex> &sArrUser, int key)
{
    int mid, low, high;
    low = 0;
    high = sArrUser.getSize() - 1;
    while (low <= high)
    {
        mid = (low + high) / 2;

        if (sArrUser[mid].regNo == key)
            return sArrUser[mid].internalID;

        else if (sArrUser[mid].regNo < key)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}
