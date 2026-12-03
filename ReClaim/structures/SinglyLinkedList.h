#pragma once
#include "../models/Item.h"

template <typename T>
struct Node {
    T data;
    Node *next;

    Node(T data) : data(data), next(nullptr) {}

};

template <typename T>
class SingleLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
    SingleLinkedList() : size(0), head(nullptr), tail(nullptr) {}

    bool isEmpty () {
        return head == nullptr;
    }

    void append(T data) {
        // Insert At End function

        Node<T>* newNode = new Node<T>(data);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node<T>* currentNode = head;
        while (currentNode->next != NULL) {
            currentNode = currentNode->next;
        }

        currentNode->next = newNode;
        
    }

    bool remove (T) {}

};