#include "./structures/SinglyLinkedList.h"

template <typename T>
const SingleNode<T> *SingleLinkedList<T>::getHead() const
{
    return head;
}

template <typename T>
SingleNode<T> *SingleLinkedList<T>::getHead()
{
    return head;
}

template <typename T>
bool SingleLinkedList<T>::isEmpty()
{
    return head == nullptr;
}

template <typename T>
void SingleLinkedList<T>::append(T data)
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