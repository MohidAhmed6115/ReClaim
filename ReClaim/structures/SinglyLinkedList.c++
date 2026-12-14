/**
 * @brief Gets the first node for read-only access.
 * @return A pointer to the const first node, or nullptr if the list is empty.
 */
template <typename T>
const SingleNode<T> *SingleLinkedList<T>::getHead() const
{
    return head;
}
/**
 * @brief Gets the first node for mutable access.
 * @return A pointer to the first node, or nullptr if the list is empty.
 */
template <typename T>
SingleNode<T> *SingleLinkedList<T>::getHead()
{
    return head;
}
/**
 * @brief Checks whether the list is empty.
 * @return true if the list has no nodes.
 */

template <typename T>
bool SingleLinkedList<T>::isEmpty()
{
    return head == nullptr;
}
/**
 * @brief Adds a new node at the end of the list.
 * @param data Value to copy into the new node.
 * @return A pointer to the value stored in the new node.
 */
template <typename T>
T *SingleLinkedList<T>::append(T data)
{
    // Insert At End function

    SingleNode<T> *newSingleNode = new SingleNode<T>(data);

    if (head == nullptr)
    {
        head = newSingleNode;
        size++;
        return &newSingleNode->data;
    }

    SingleNode<T> *currentSingleNode = head;
    while (currentSingleNode->next != NULL)
    {
        currentSingleNode = currentSingleNode->next;
    }

    currentSingleNode->next = newSingleNode;
    size++;
    return &newSingleNode->data;
}
