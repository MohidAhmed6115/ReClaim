#pragma once
#include <string>

template <typename T>
struct DoubleNode {
    T data;
    DoubleNode *prev;
    DoubleNode *next;

    DoubleNode (T data) : prev(nullptr), next(nullptr), data(data) {}
};

template <typename T>
class DoubleLinkedList {
private:
    DoubleNode<T>* head;
    DoubleNode<T>* tail;
    int size;
public:
    
    DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoubleLinkedList() {
		clear();
	}

    void clear ();

    DoubleNode<T>* getHead () const;

    void append(T data);

};

#include "DoubleLinkedList.c++"
