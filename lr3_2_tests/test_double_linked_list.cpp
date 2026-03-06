#include "DoubleLinkedList.h"
#include <gtest/gtest.h>

TEST(DLLTest, DefaultConstructorEmpty) {
  DoubleLinkedList list;
  EXPECT_TRUE(list.isEmpty());
}

TEST(DLLTest, AddFrontAndBack) {
  DoubleLinkedList list;
  list.addBack("b");
  list.addFront("a");
  list.addBack("c");
  EXPECT_TRUE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
  EXPECT_TRUE(list.contains("c"));
}

TEST(DLLTest, RemoveFront) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.removeFront();
  EXPECT_FALSE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
}

TEST(DLLTest, RemoveBack) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.removeBack();
  EXPECT_TRUE(list.contains("a"));
  EXPECT_FALSE(list.contains("b"));
}

TEST(DLLTest, RemoveFrontSingleElement) {
  DoubleLinkedList list;
  list.addBack("x");
  list.removeFront();
  EXPECT_TRUE(list.isEmpty());
}

TEST(DLLTest, RemoveBackSingleElement) {
  DoubleLinkedList list;
  list.addBack("x");
  list.removeBack();
  EXPECT_TRUE(list.isEmpty());
}

TEST(DLLTest, InsertAfter) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("c");
  bool ok = list.insertAfter("a", "b");
  EXPECT_TRUE(ok);
  EXPECT_TRUE(list.contains("b"));
}

TEST(DLLTest, InsertAfterNotExists) {
  DoubleLinkedList list;
  list.addBack("x");
  bool ok = list.insertAfter("z", "y");
  EXPECT_FALSE(ok);
}

TEST(DLLTest, InsertBefore) {
  DoubleLinkedList list;
  list.addBack("b");
  list.addBack("c");
  bool ok = list.insertBefore("b", "a");
  EXPECT_TRUE(ok);
  EXPECT_TRUE(list.contains("a"));
}

TEST(DLLTest, InsertBeforeNotExists) {
  DoubleLinkedList list;
  list.addBack("x");
  bool ok = list.insertBefore("z", "y");
  EXPECT_FALSE(ok);
}

TEST(DLLTest, RemoveAfter) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("c");
  bool ok = list.removeAfter("a");
  EXPECT_TRUE(ok);
  EXPECT_FALSE(list.contains("b"));
  EXPECT_TRUE(list.contains("c"));
}

TEST(DLLTest, RemoveBefore) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("c");
  bool ok = list.removeBefore("c");
  EXPECT_TRUE(ok);
  EXPECT_FALSE(list.contains("b"));
  EXPECT_TRUE(list.contains("a"));
}

TEST(DLLTest, RemoveValue) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("a"); // Дубликат
  list.addBack("c");
  list.removeValue("a");
  EXPECT_FALSE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
  EXPECT_TRUE(list.contains("c"));
}

TEST(DLLTest, Contains) {
  DoubleLinkedList list;
  list.addBack("hello");
  EXPECT_TRUE(list.contains("hello"));
  EXPECT_FALSE(list.contains("world"));
}

TEST(DLLTest, Clear) {
  DoubleLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.clear();
  EXPECT_TRUE(list.isEmpty());
}

TEST(DLLTest, WriteAndReadFile) {
  DoubleLinkedList list;
  list.addBack("alpha");
  list.addBack("beta");
  const std::string fname = "/tmp/dll_test.txt";
  list.writeFile(fname);

  DoubleLinkedList list2;
  list2.readFile(fname);
  EXPECT_TRUE(list2.contains("alpha"));
  EXPECT_TRUE(list2.contains("beta"));
}

TEST(DoubleLinkedListTest, CoverageGaps) {
  DoubleLinkedList dll;
  EXPECT_NO_THROW(dll.showForward());
  EXPECT_NO_THROW(dll.showBackward());
  dll.removeFront();
  dll.removeBack();
  dll.removeAfter("none");
  dll.removeBefore("none");
  dll.insertBefore("none", "val");
  dll.insertAfter("none", "val");
  dll.removeValue("none");

  dll.addFront("2");
  dll.addFront("1");
  dll.addBack("3");
  dll.addBack("4");

  EXPECT_NO_THROW(dll.showForward());
  EXPECT_NO_THROW(dll.showBackward());

  dll.insertBefore("1", "0");
  dll.insertAfter("4", "5");
  dll.removeBefore("0");
  dll.removeBefore("1");
  dll.removeAfter("5");
  dll.removeAfter("4");
  dll.removeValue("4");
  dll.removeValue("1");
  dll.removeValue("missing");

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  dll.readFile("/invalid/path.txt");
  dll.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
