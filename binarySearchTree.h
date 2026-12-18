#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include "binaryTree.h"

template <typename T>
class BinarySearchTree : public BinaryTree<T> {
public:
        using BinaryTree<T>::BinaryTree;

        bool search(const T& key) const {
                const BinaryTreeNode<T> *current = this->root;
                while (current != nullptr) {
                        if (key == current->info) {
                                return true;
                        }
                        if (key < current->info) {
                                current = current->left;
                        } else {
                                current = current->right;
                        }
                }
                return false;
        }

        void insert(const T& key) {
                BinaryTreeNode<T> **link = &this->root;
                while (*link != nullptr) {
                        if (key == (*link)->info) {
                                return;
                        }
                        if (key < (*link)->info) {
                                link = &(*link)->left;
                        } else {
                                link = &(*link)->right;
                        }
                }
                *link = new BinaryTreeNode<T>(key);
        }

        void remove(const T& key) {
                BinaryTreeNode<T> **link = &this->root;
                while (*link != nullptr && !(key == (*link)->info)) {
                        if (key < (*link)->info) {
                                link = &(*link)->left;
                        } else {
                                link = &(*link)->right;
                        }
                }
                if (*link == nullptr) {
                        return;
                }

                BinaryTreeNode<T> *target = *link;
                if (target->left == nullptr) {
                        *link = target->right;
                        delete target;
                } else if (target->right == nullptr) {
                        *link = target->left;
                        delete target;
                } else {
                        BinaryTreeNode<T> **maxLink = &target->left;
                        while ((*maxLink)->right != nullptr) {
                                maxLink = &(*maxLink)->right;
                        }
                        BinaryTreeNode<T> *maxNode = *maxLink;
                        target->info = maxNode->info;
                        *maxLink = maxNode->left;
                        delete maxNode;
                }
        }
};

#endif
