#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <string>
#include <iostream>
#include <fstream>

class BinaryTree {
private:
    struct TreeNode {
        int key;
        TreeNode* left_child;
        TreeNode* right_child;

        TreeNode(int val) : key(val), left_child(nullptr), right_child(nullptr) {}
    };

    TreeNode* root_node;

    // Вспомогательные рекурсивные функции
    TreeNode* insertRecursive(TreeNode* node, int value);
    TreeNode* searchRecursive(TreeNode* node, int value) const;
    TreeNode* removeRecursive(TreeNode* node, int value);
    TreeNode* findMin(TreeNode* node) const;
    void inorderRecursive(TreeNode* node) const;
    void printTreeRecursive(TreeNode* node, int space) const;
    void clearRecursive(TreeNode* node);
    void writeRecursive(TreeNode* node, std::ofstream& file) const;
    void printTwoChildrenRecursive(TreeNode* node) const;
    bool isFullRecursive(TreeNode* node) const;

public:
    BinaryTree();
    ~BinaryTree();

    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    void insert(int value);
    bool search(int value) const;
    void remove(int value);
    
    // Информационные методы
    [[nodiscard]] bool isFull() const;
    void printInOrder() const;
    void printStructure() const;
    void printNodesWithTwoChildren() const;
    void clear();

    // Файлы
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
};

#endif // BINARY_TREE_H
