#include <stdexcept>

/**
 * @brief Fress all notes in the report Index
 */
template <typename T>
BinaryTree<T>::~BinaryTree()
{
    clearTree(root);
}
/**
 * @brief Deletes a subtree by clearing its children before deleting its root.
 * @param node Root of the subtree to clear, or nullptr for an empty subtree.
 */
template <typename T>
void BinaryTree<T>::clearTree(TreeNode<T> *node)
{
    if (node == nullptr)
        return;

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}
/**
 * @brief Adds a report pointer to the BST using the report ID as its key.
 * @param id ID of the report to index.
 * @param location Pointer to the report stored in its category list.
 * @throws std::runtime_error If the ID already exists in the tree.
 */


template <typename T>
void BinaryTree<T>::insert(int id, Item *location)
{
    TreeNode<T> *newTreeNode = new TreeNode<T>(id, location);
    if (root == nullptr)
    {
        root = newTreeNode;
        return;
    }

    bool isGreater = false;
    bool isEqual = false;

    TreeNode<T> *currentTreeNode = root;
    TreeNode<T> *prevTreeNode = nullptr;
    while (currentTreeNode != nullptr)
    {
        prevTreeNode = currentTreeNode;
        if (id > currentTreeNode->key)
        {
            currentTreeNode = currentTreeNode->right;
            isGreater = true;
        }
        else if (id < currentTreeNode->key)
        {
            currentTreeNode = currentTreeNode->left;
            isGreater = false;
        }
        else
        {
            isEqual = true;
            break;
        }
    }

    if (isEqual)
    {
        delete newTreeNode;
        newTreeNode = nullptr;
        throw std::runtime_error("Duplicates aren't allowed");
    }

    if (isGreater)
        prevTreeNode->right = newTreeNode;
    else
        prevTreeNode->left = newTreeNode;
}
/**
 * @brief Searches the BST for a report by ID.
 * @param key ID of the report to find.
 * @return Pointer to the stored report, or nullptr if the ID is absent.
 */
template <typename T>
Item *BinaryTree<T>::search(int key)
{
    TreeNode<T> *currentTreeNode = root;

    while (currentTreeNode != nullptr && key != currentTreeNode->key)
    {
        if (key > currentTreeNode->key)
            currentTreeNode = currentTreeNode->right;
        else if (key < currentTreeNode->key)
            currentTreeNode = currentTreeNode->left;
    }

    return currentTreeNode == nullptr ? nullptr : currentTreeNode->data;
}
