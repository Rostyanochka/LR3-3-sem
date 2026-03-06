#include "BinaryTree.h"
#include <iomanip> // Для форматирования вывода дерева

BinaryTree::BinaryTree() : root_node(nullptr) {}

BinaryTree::~BinaryTree() { clear(); }

void BinaryTree::clear() {
  clearRecursive(root_node);
  root_node = nullptr;
}

void BinaryTree::clearRecursive(TreeNode *node) {
  if (node != nullptr) {
    clearRecursive(node->left_child);
    clearRecursive(node->right_child);
    delete node;
  }
}

// --- Вставка ---
void BinaryTree::insert(int value) {
  root_node = insertRecursive(root_node, value);
}

BinaryTree::TreeNode *BinaryTree::insertRecursive(TreeNode *node, int value) {
  if (node == nullptr) {
    return new TreeNode(value);
  }
  if (value < node->key) {
    node->left_child = insertRecursive(node->left_child, value);
  } else if (value > node->key) {
    node->right_child = insertRecursive(node->right_child, value);
  }
  // Если value == key, дубликат игнорируем (или обновляем, по желанию)
  return node;
}

// --- Поиск ---
bool BinaryTree::search(int value) const {
  return searchRecursive(root_node, value) != nullptr;
}

BinaryTree::TreeNode *BinaryTree::searchRecursive(TreeNode *node,
                                                  int value) const {
  if (node == nullptr || node->key == value) {
    return node;
  }
  if (value < node->key) {
    return searchRecursive(node->left_child, value);
  }
  return searchRecursive(node->right_child, value);
}

// --- Удаление ---
void BinaryTree::remove(int value) {
  root_node = removeRecursive(root_node, value);
}

BinaryTree::TreeNode *BinaryTree::findMin(TreeNode *node) const {
  while (node->left_child != nullptr) {
    node = node->left_child;
  }
  return node;
}

BinaryTree::TreeNode *BinaryTree::removeRecursive(TreeNode *node, int value) {
  if (node == nullptr)
    return nullptr;

  if (value < node->key) {
    node->left_child = removeRecursive(node->left_child, value);
  } else if (value > node->key) {
    node->right_child = removeRecursive(node->right_child, value);
  } else {
    // Узел найден
    // Случай 1: Нет детей или один ребенок
    if (node->left_child == nullptr) {
      TreeNode *temp = node->right_child;
      delete node;
      return temp;
    } else if (node->right_child == nullptr) {
      TreeNode *temp = node->left_child;
      delete node;
      return temp;
    }

    // Случай 2: Два ребенка
    TreeNode *temp = findMin(node->right_child);
    node->key = temp->key;
    node->right_child = removeRecursive(node->right_child, temp->key);
  }
  return node;
}

// --- Печать и обход ---
void BinaryTree::printInOrder() const {
  inorderRecursive(root_node);
  std::cout << std::endl;
}

void BinaryTree::inorderRecursive(TreeNode *node) const {
  if (node != nullptr) {
    inorderRecursive(node->left_child);
    std::cout << node->key << " ";
    inorderRecursive(node->right_child);
  }
}

void BinaryTree::printStructure() const { printTreeRecursive(root_node, 0); }

void BinaryTree::printTreeRecursive(TreeNode *node, int space) const {
  const int COUNT = 5;
  if (node == nullptr)
    return;

  space += COUNT;
  printTreeRecursive(node->right_child, space);

  std::cout << std::endl;
  for (int i = COUNT; i < space; i++)
    std::cout << " ";
  std::cout << node->key << "\n";

  printTreeRecursive(node->left_child, space);
}

void BinaryTree::printNodesWithTwoChildren() const {
  printTwoChildrenRecursive(root_node);
  std::cout << std::endl;
}

void BinaryTree::printTwoChildrenRecursive(TreeNode *node) const {
  if (node == nullptr)
    return;
  if (node->left_child != nullptr && node->right_child != nullptr) {
    std::cout << node->key << " ";
  }
  printTwoChildrenRecursive(node->left_child);
  printTwoChildrenRecursive(node->right_child);
}

bool BinaryTree::isFull() const { return isFullRecursive(root_node); }

bool BinaryTree::isFullRecursive(TreeNode *node) const {
  if (node == nullptr)
    return true;
  if (node->left_child == nullptr && node->right_child == nullptr)
    return true;
  if (node->left_child != nullptr && node->right_child != nullptr) {
    return isFullRecursive(node->left_child) &&
           isFullRecursive(node->right_child);
  }
  return false;
}

// --- Файлы ---
void BinaryTree::readFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "ERR: Cannot open " << filename << std::endl;
    return;
  }
  clear();
  int val;
  while (file >> val) {
    insert(val);
  }
  file.close();
}

void BinaryTree::writeFile(const std::string &filename) const {
  std::ofstream file(filename);
  if (!file.is_open())
    return;
  writeRecursive(root_node, file);
  file.close();
}

void BinaryTree::writeRecursive(TreeNode *node, std::ofstream &file) const {
  if (node != nullptr) {
    writeRecursive(node->left_child,
                   file); // Сохраняем inorder, чтобы было отсортировано?
    // Или preorder, чтобы структуру восстановить? Обычно просто данные.
    file << node->key << std::endl;
    writeRecursive(node->right_child, file);
  }
}
