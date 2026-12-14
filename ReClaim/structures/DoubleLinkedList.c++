

/** @brief Deletes all nodes and resets the head, tail, and size. */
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
/**
 * @brief Gets the first node of the list.
 * @return A pointer to the first node, or nullptr if the list is empty.
 */
template <typename T>
DoubleNode<T> *DoubleLinkedList<T>::getHead() const
{
    return head;
}
/**
 * @brief Adds a new node at the end of the list.
 * @param data Value to store in the new node.
 */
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
