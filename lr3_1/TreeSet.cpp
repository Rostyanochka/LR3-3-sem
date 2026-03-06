#include "TreeSet.h"
#include <fstream>
#include <iostream>
#include <vector>

TreeSet::TreeSet() : root(nullptr), _size(0) {}

TreeSet::~TreeSet() { clear(); }

void TreeSet::clearRecursive(TreeNode *node) {
  if (node) {
    clearRecursive(node->left);
    clearRecursive(node->right);
    delete node;
  }
}

void TreeSet::clear() {
  clearRecursive(root);
  root = nullptr;
  _size = 0;
}

TreeSet::TreeNode *
TreeSet::insertRecursive(TreeNode *node, const std::string &val, bool &added) {
  if (!node) {
    added = true;
    return new TreeNode(val);
  }
  if (val < node->value) {
    node->left = insertRecursive(node->left, val, added);
  } else if (val > node->value) {
    node->right = insertRecursive(node->right, val, added);
  }
  return node;
}

void TreeSet::add(const std::string &value) {
  bool added = false;
  root = insertRecursive(root, value, added);
  if (added) {
    _size++;
  }
}

TreeSet::TreeNode *TreeSet::findMin(TreeNode *node) const {
  while (node && node->left) {
    node = node->left;
  }
  return node;
}

TreeSet::TreeNode *TreeSet::removeRecursive(TreeNode *node,
                                            const std::string &val,
                                            bool &removed) {
  if (!node)
    return nullptr;

  if (val < node->value) {
    node->left = removeRecursive(node->left, val, removed);
  } else if (val > node->value) {
    node->right = removeRecursive(node->right, val, removed);
  } else {
    removed = true;
    if (!node->left) {
      TreeNode *temp = node->right;
      delete node;
      return temp;
    } else if (!node->right) {
      TreeNode *temp = node->left;
      delete node;
      return temp;
    }
    TreeNode *temp = findMin(node->right);
    node->value = temp->value;
    bool dummy = false;
    node->right = removeRecursive(node->right, temp->value, dummy);
  }
  return node;
}

void TreeSet::remove(const std::string &value) {
  bool removed = false;
  root = removeRecursive(root, value, removed);
  if (removed) {
    _size--;
  }
}

bool TreeSet::containsRecursive(TreeNode *node, const std::string &val) const {
  if (!node)
    return false;
  if (val == node->value)
    return true;
  if (val < node->value)
    return containsRecursive(node->left, val);
  return containsRecursive(node->right, val);
}

bool TreeSet::contains(const std::string &value) const {
  return containsRecursive(root, value);
}

void TreeSet::displayRecursive(TreeNode *node) const {
  if (node) {
    displayRecursive(node->left);
    std::cout << node->value << " ";
    displayRecursive(node->right);
  }
}

void TreeSet::display() const {
  if (!root) {
    std::cout << "Set is empty.\n";
    return;
  }
  displayRecursive(root);
  std::cout << std::endl;
}

int TreeSet::size() const { return _size; }

void TreeSet::readFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file: " << filename << std::endl;
    return;
  }
  std::string line;
  while (std::getline(file, line)) {
    add(line);
  }
  file.close();
}

void TreeSet::writeFile(const std::string &filename) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file for writing: " << filename << std::endl;
    return;
  }

  // In-order traversal to write sorted values
  std::vector<TreeNode *> stack;
  TreeNode *curr = root;
  while (curr || !stack.empty()) {
    while (curr) {
      stack.push_back(curr);
      curr = curr->left;
    }
    curr = stack.back();
    stack.pop_back();
    file << curr->value << "\n";
    curr = curr->right;
  }

  file.close();
}
