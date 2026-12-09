#include "./structures/DoubleLinkedList.h"

template <typename T>
void DoubleLinkedList<T>::clear()
{
    DoubleNode<T> *currentNode = head;
    while (currentNode != nullptr)
    {
        DoubleNode<T> *del = currentNode;
        currentNode = currentNode->next;
        delete del;
    }

    head = tail = nullptr;
    size = 0;
}
template <typename T>
DoubleNode<T> *DoubleLinkedList<T>::getHead() const
{
    return head;
}
template <typename T>
void DoubleLinkedList<T>::append(T data)
{

    DoubleNode<T> *newDoubleNode = new DoubleNode(data);

    if (head == nullptr && tail == nullptr)
    {
        head = tail = newDoubleNode;
        size++;
        return;
    }

    tail->next = newDoubleNode;
    newDoubleNode->prev = tail;
    tail = newDoubleNode;
}