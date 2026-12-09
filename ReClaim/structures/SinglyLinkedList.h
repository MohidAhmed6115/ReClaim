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

    const SingleNode<T>* getHead() const {
        return head;
    }

    SingleNode<T>* getHead(){
        return head;
    }

    bool isEmpty()
    {
        return head == nullptr;
    }

    void append(T data)
    {
        // Insert At End function

        SingleNode<T> *newSingleNode = new SingleNode<T>(data);

        if (head == nullptr)
        {
            head = newSingleNode;
            size++;
            return;
        }

        SingleNode<T> *currentSingleNode = head;
        while (currentSingleNode->next != NULL)
        {
            currentSingleNode = currentSingleNode->next;
        }

        currentSingleNode->next = newSingleNode;
        size++;
    }
};