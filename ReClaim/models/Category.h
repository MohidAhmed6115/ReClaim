#pragma once
#include "./Item.h"
#include "../structures/SinglyLinkedList.h"


struct Category
{
    SingleLinkedList<Item> lostItems;
    SingleLinkedList<Item> foundItems;
};
