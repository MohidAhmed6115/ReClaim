#pragma once
#include <stdexcept>
#include "../structures/DynamicArray.h"
#include "../models/User.h"
#include "../models/RegNoIndex.h"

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