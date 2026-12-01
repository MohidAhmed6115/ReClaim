#pragma once
#include <stdexcept>
#include "../structures/DynamicArray.h"
#include "../models/User.h"
#include "../models/RegNoIndex.h"

int binarySearch(DynamicArray<RegNoIndex> &sArrUser, int key);

int binarySearch(DynamicArray<User> &pArrUser, int key);
