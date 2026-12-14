#include "SelectionSort.h"

/**
 * @brief Sorts the registration index by registration number in ascending order.
 * @param[in,out] sArrUser Registration index to sort in place.
 */
void selectionSort(DynamicArray<RegNoIndex> &sArrUser){
    for (int i = 0; i < sArrUser.getSize() - 1; i++ ){
        int min_index = i;
        for (int j = i+1; j < sArrUser.getSize(); j++){
            if (sArrUser[min_index].regNo > sArrUser[j].regNo)  min_index = j;
        }

        if (min_index != i) {
            RegNoIndex temp = sArrUser[i];
            sArrUser[i] = sArrUser[min_index];
            sArrUser[min_index] = temp; 
        }

    }
}