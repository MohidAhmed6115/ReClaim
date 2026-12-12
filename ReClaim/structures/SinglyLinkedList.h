#pragma once
#include "../models/Item.h"

template <typename T>
struct SingleNode
{
    T data;
    SingleNode *next;

    SingleNode(T data) : data(data), next(nullptr) {}
};

template <typename T>
class SingleLinkedList
{
private:
    SingleNode<T> *head;
    SingleNode<T> *tail;
    int size;

public:
    SingleLinkedList() : size(0), head(nullptr), tail(nullptr) {}

    const SingleNode<T> *getHead() const;

    SingleNode<T> *getHead();

    bool isEmpty();

    void append(T data);
};

#include "SinglyLinkedList.c++"
