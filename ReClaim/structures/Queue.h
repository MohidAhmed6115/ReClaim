#pragma once
#include <stdexcept>

#include "./structures/SinglyLinkedList.h"

template <typename T>
class Queue {
private:
    SingleNode<T>* top;
    int size;
public:
    Queue() : top(nullptr), size(0) {}
    ~Queue() {
        clear();
    }


    void enQueue (T data);
    void deQueue ();
    void clear ();
    T peekFront();
    T peekEnd();
    int getSize();

};

#include "Queue.c++"