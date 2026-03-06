#include "BinaryTree.h"
#include <gtest/gtest.h>

TEST(BinaryTreeTest, DefaultConstructor) {
  BinaryTree tree;
  // Дерево пустое, isFull должен вернуть true (пустое дерево считается полным)
  EXPECT_TRUE(tree.isFull());
}

TEST(BinaryTreeTest, InsertAndSearch) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  EXPECT_TRUE(tree.search(5));
  EXPECT_TRUE(tree.search(3));
  EXPECT_TRUE(tree.search(7));
}

TEST(BinaryTreeTest, SearchNotFound) {
  BinaryTree tree;
  tree.insert(10);
  EXPECT_FALSE(tree.search(99));
}

TEST(BinaryTreeTest, InsertDuplicate) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(5); // Дубликаты игнорируются
  // Дерево не должно упасть
  EXPECT_TRUE(tree.search(5));
}

TEST(BinaryTreeTest, RemoveLeaf) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  tree.remove(3);
  EXPECT_FALSE(tree.search(3));
  EXPECT_TRUE(tree.search(5));
  EXPECT_TRUE(tree.search(7));
}

TEST(BinaryTreeTest, RemoveNodeWithOneChild) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(2); // Левый ребёнок у 3
  tree.remove(3);
  EXPECT_FALSE(tree.search(3));
  EXPECT_TRUE(tree.search(2));
}

TEST(BinaryTreeTest, RemoveNodeWithTwoChildren) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  tree.insert(6);
  tree.insert(8);
  tree.remove(7); // У 7 два ребёнка
  EXPECT_FALSE(tree.search(7));
  EXPECT_TRUE(tree.search(5));
  EXPECT_TRUE(tree.search(6));
  EXPECT_TRUE(tree.search(8));
}

TEST(BinaryTreeTest, RemoveRoot) {
  BinaryTree tree;
  tree.insert(5);
  tree.remove(5);
  EXPECT_FALSE(tree.search(5));
}

TEST(BinaryTreeTest, RemoveNotExisting) {
  BinaryTree tree;
  tree.insert(5);
  tree.remove(99); // Не должен падать
  EXPECT_TRUE(tree.search(5));
}

TEST(BinaryTreeTest, IsFullTrue) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  // Корень с двумя детьми-листьями — полное дерево
  EXPECT_TRUE(tree.isFull());
}

TEST(BinaryTreeTest, IsFullFalse) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3); // Только один ребёнок — не полное
  EXPECT_FALSE(tree.isFull());
}

TEST(BinaryTreeTest, PrintInOrderDoesNotCrash) {
  BinaryTree tree;
  for (int v : {5, 3, 7, 1, 4, 6, 8})
    tree.insert(v);
  EXPECT_NO_THROW(tree.printInOrder());
}

TEST(BinaryTreeTest, PrintStructureDoesNotCrash) {
  BinaryTree tree;
  tree.insert(10);
  tree.insert(5);
  tree.insert(15);
  EXPECT_NO_THROW(tree.printStructure());
}

TEST(BinaryTreeTest, PrintNodesWithTwoChildrenDoesNotCrash) {
  BinaryTree tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  EXPECT_NO_THROW(tree.printNodesWithTwoChildren());
}

TEST(BinaryTreeTest, Clear) {
  BinaryTree tree;
  tree.insert(1);
  tree.insert(2);
  tree.insert(3);
  tree.clear();
  EXPECT_FALSE(tree.search(1));
  EXPECT_FALSE(tree.search(2));
  EXPECT_TRUE(tree.isFull()); // Пустое дерево полное
}

TEST(BinaryTreeTest, WriteAndReadFile) {
  BinaryTree tree;
  for (int v : {5, 3, 7, 1, 4})
    tree.insert(v);

  const std::string fname = "/tmp/tree_test.txt";
  tree.writeFile(fname);

  BinaryTree tree2;
  tree2.readFile(fname);

  EXPECT_TRUE(tree2.search(1));
  EXPECT_TRUE(tree2.search(3));
  EXPECT_TRUE(tree2.search(4));
  EXPECT_TRUE(tree2.search(5));
  EXPECT_TRUE(tree2.search(7));
}

TEST(BinaryTreeTest, LargeInsertAndSearch) {
  BinaryTree tree;
  for (int i = 1; i <= 100; ++i)
    tree.insert(i);
  for (int i = 1; i <= 100; ++i)
    EXPECT_TRUE(tree.search(i));
  EXPECT_FALSE(tree.search(0));
  EXPECT_FALSE(tree.search(101));
}

TEST(BinaryTreeTest, CoverageGaps) {
  BinaryTree tree;
  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  tree.readFile("/invalid/path.txt");
  tree.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
