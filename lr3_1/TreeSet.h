#pragma once

#include <string>

// String-based Binary Search Tree representing a Set
class TreeSet {
private:
  struct TreeNode {
    std::string value;
    TreeNode *left;
    TreeNode *right;
    TreeNode(const std::string &val)
        : value(val), left(nullptr), right(nullptr) {}
  };

  TreeNode *root;
  int _size;

  void clearRecursive(TreeNode *node);
  TreeNode *insertRecursive(TreeNode *node, const std::string &val,
                            bool &added);
  bool containsRecursive(TreeNode *node, const std::string &val) const;
  void displayRecursive(TreeNode *node) const;
  TreeNode *removeRecursive(TreeNode *node, const std::string &val,
                            bool &removed);
  TreeNode *findMin(TreeNode *node) const;

public:
  TreeSet();
  ~TreeSet();

  void add(const std::string &value);
  void remove(const std::string &value);
  bool contains(const std::string &value) const;
  int size() const;
  void clear();
  void display() const;

  void readFile(const std::string &filename);
  void writeFile(const std::string &filename) const;
};
