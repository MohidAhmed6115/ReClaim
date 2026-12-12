#include <stdexcept>

template <typename T>
BinaryTree<T>::~BinaryTree()
{
    clearTree(root);
}

template <typename T>
void BinaryTree<T>::clearTree(TreeNode<T> *node)
{
    if (node == nullptr)
        return;

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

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
