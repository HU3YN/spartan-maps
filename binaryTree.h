#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>

template <typename T>
struct BinaryTreeNode {
        T info;
        BinaryTreeNode<T> *left;
        BinaryTreeNode<T> *right;

        BinaryTreeNode(const T& _info) : info(_info),
                        left(nullptr), right(nullptr) {}
};

template <typename T>
class BinaryTree {
protected:
        BinaryTreeNode<T> *root;

public:
        BinaryTree(){
                root = nullptr;
        }

        BinaryTree(const T& value){
                root = new BinaryTreeNode<T>(value);
        }

        BinaryTree(const BinaryTree<T>& other){
                root = nullptr;
                copy(other);
        }

        BinaryTree<T>& operator=(const BinaryTree<T>& other) {
                copy(other);
                return *this;
        }

        virtual ~BinaryTree() {
                destroy(root);
                root = nullptr;
        }

        bool isEmpty() const {
                return root == nullptr;
        }

        int countNodes() const {
                return countNodes(root);
        }

        int countLeaves() const {
                return countLeaves(root);
        }

        int height() const {
                return height(root);
        }

        void copy(const BinaryTree<T>& other) {
                if (this == &other) {
                        return;
                }
                BinaryTreeNode<T> *newRoot = copyNodes(other.root);
                destroy(root);
                root = newRoot;
        }

        void inOrderTraversal(std::vector<T>& arr) const {
                inOrder(root, arr);
        }

        void preOrderTraversal(std::vector<T>& arr) const {
                preOrder(root, arr);
        }

        void postOrderTraversal(std::vector<T>& arr) const {
                postOrder(root, arr);
        }

private:
        static void destroy(BinaryTreeNode<T> *node) {
                if (node == nullptr) {
                        return;
                }
                destroy(node->left);
                destroy(node->right);
                delete node;
        }

        static BinaryTreeNode<T>* copyNodes(const BinaryTreeNode<T> *node) {
                if (node == nullptr) {
                        return nullptr;
                }
                BinaryTreeNode<T> *newNode = new BinaryTreeNode<T>(node->info);
                newNode->left = copyNodes(node->left);
                newNode->right = copyNodes(node->right);
                return newNode;
        }

        static int countNodes(const BinaryTreeNode<T> *node) {
                if (node == nullptr) {
                        return 0;
                }
                return 1 + countNodes(node->left) + countNodes(node->right);
        }

        static int countLeaves(const BinaryTreeNode<T> *node) {
                if (node == nullptr) {
                        return 0;
                }
                if (node->left == nullptr && node->right == nullptr) {
                        return 1;
                }
                return countLeaves(node->left) + countLeaves(node->right);
        }

        static int height(const BinaryTreeNode<T> *node) {
                if (node == nullptr) {
                        return -1;
                }
                int leftHeight = height(node->left);
                int rightHeight = height(node->right);
                if (leftHeight > rightHeight) {
                        return 1 + leftHeight;
                }
                return 1 + rightHeight;
        }

        static void inOrder(const BinaryTreeNode<T> *node, std::vector<T>& arr) {
                if (node == nullptr) {
                        return;
                }
                inOrder(node->left, arr);
                arr.push_back(node->info);
                inOrder(node->right, arr);
        }

        static void preOrder(const BinaryTreeNode<T> *node, std::vector<T>& arr) {
                if (node == nullptr) {
                        return;
                }
                arr.push_back(node->info);
                preOrder(node->left, arr);
                preOrder(node->right, arr);
        }

        static void postOrder(const BinaryTreeNode<T> *node, std::vector<T>& arr) {
                if (node == nullptr) {
                        return;
                }
                postOrder(node->left, arr);
                postOrder(node->right, arr);
                arr.push_back(node->info);
        }
};

#endif
