#pragma once
#include "./structures/Queue.h"

template <typename T>
void Queue<T>::enQueue(T data) {
    SingleNode<T>* newNode = new SingleNode<T>(data);
    if (top == nullptr) {
        top = newNode;
        size++;
        return;
    }

    SingleNode<T>* currentNode = top;
    while (currentNode->next != nullptr) {
        currentNode = currentNode->next;
    }

    currentNode->next = newNode;
    size++;

}
template <typename T>
void Queue<T>::deQueue() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    SingleNode<T>* currentNode = top;
    top = top->next;
    delete currentNode;
    currentNode = nullptr;
    size--;

}

template <typename T>
T Queue<T>::peekFront() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    return top->data;

}

template <typename T>
T Queue<T>::peekEnd() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    SingleNode<T>* currentNode = top;
    while (currentNode->next != nullptr) {
        currentNode = currentNode->next;
    }

    return currentNode->data;

}

template <typename T>
int Queue<T>::getSize() {

    return size;

}

template <typename T>
void Queue<T>::clear() {

    SingleNode<T>* currentNode = top;
    while (currentNode != nullptr) {
        SingleNode<T>* nextNode = currentNode->next;

        delete currentNode;
        currentNode = nullptr;

        currentNode = nextNode;

    }

    top = nullptr;
    size = 0;
}

