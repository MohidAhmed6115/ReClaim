#pragma once

#include "../models/Item.h"

template <typename T>
struct TreeNode
{
    int key;
    Item *data;
    TreeNode<T> *left;
    TreeNode<T> *right;

    TreeNode(int key, Item *data)
        : key(key), data(data), left(nullptr), right(nullptr) {}
};

template <typename T>
class BinaryTree
{
private:
    TreeNode<T> *root;

    void clearTree(TreeNode<T> *node);

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree();

    void insert(int id, Item *location);
    Item *search(int key);
};

#include "BinarySearchTree.c++"
