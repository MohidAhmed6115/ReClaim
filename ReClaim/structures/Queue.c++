#pragma once
#include "./structures/Queue.h"
/**
 * @brief Adds a value to the back of the queue.
 * @param data Value to store in the new node.
 */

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
/**
 * @brief Removes the front node from the queue.
 * @throws std::runtime_error If the queue is empty.
 */

template <typename T>
void Queue<T>::deQueue() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    SingleNode<T>* currentNode = top;
    top = top->next;
    delete currentNode;
    currentNode = nullptr;
    size--;

}
/**
 * @brief Reads the oldest queued value while leaving it in the queue.
 * @return A copy of the front value.
 * @throws std::runtime_error If the queue is empty.
 */

template <typename T>
T Queue<T>::peekFront() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    return top->data;

}
/**
 * @brief Reads the newest queued value while leaving it in the queue.
 * @return A copy of the back value.
 * @throws std::runtime_error If the queue is empty.
 */

template <typename T>
T Queue<T>::peekEnd() {

    if (size == 0) throw std::runtime_error("Queue is underflow");

    SingleNode<T>* currentNode = top;
    while (currentNode->next != nullptr) {
        currentNode = currentNode->next;
    }

    return currentNode->data;

}
/**
 * @brief Gets the number of values currently queued.
 * @return The number of queued values.
 */
template <typename T>
int Queue<T>::getSize() {

    return size;

}
/** @brief Deletes all queued nodes and resets the front pointer and size. */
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

