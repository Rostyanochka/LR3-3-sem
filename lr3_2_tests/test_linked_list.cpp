#include "LinkedList.h"
#include <gtest/gtest.h>

// --- Базовое состояние ---
TEST(LinkedListTest, DefaultConstructorEmpty) {
  LinkedList list;
  EXPECT_TRUE(list.isEmpty());
}

// --- addFront / addBack ---
TEST(LinkedListTest, AddFront) {
  LinkedList list;
  list.addFront("b");
  list.addFront("a");
  EXPECT_TRUE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
}

TEST(LinkedListTest, AddBack) {
  LinkedList list;
  list.addBack("first");
  list.addBack("second");
  EXPECT_TRUE(list.contains("first"));
  EXPECT_TRUE(list.contains("second"));
}

// --- insertAfter / insertBefore ---
TEST(LinkedListTest, InsertAfterExists) {
  LinkedList list;
  list.addBack("a");
  list.addBack("c");
  bool ok = list.insertAfter("a", "b");
  EXPECT_TRUE(ok);
  EXPECT_TRUE(list.contains("b"));
}

TEST(LinkedListTest, InsertAfterNotExists) {
  LinkedList list;
  list.addBack("x");
  bool ok = list.insertAfter("z", "y");
  EXPECT_FALSE(ok);
}

TEST(LinkedListTest, InsertBeforeExists) {
  LinkedList list;
  list.addBack("b");
  list.addBack("c");
  bool ok = list.insertBefore("b", "a");
  EXPECT_TRUE(ok);
  EXPECT_TRUE(list.contains("a"));
}

TEST(LinkedListTest, InsertBeforeNotExists) {
  LinkedList list;
  list.addBack("x");
  bool ok = list.insertBefore("z", "y");
  EXPECT_FALSE(ok);
}

// --- removeFront / removeBack ---
TEST(LinkedListTest, RemoveFront) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.removeFront();
  EXPECT_FALSE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
}

TEST(LinkedListTest, RemoveBack) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.removeBack();
  EXPECT_TRUE(list.contains("a"));
  EXPECT_FALSE(list.contains("b"));
}

TEST(LinkedListTest, RemoveFrontOnSingleElement) {
  LinkedList list;
  list.addBack("only");
  list.removeFront();
  EXPECT_TRUE(list.isEmpty());
}

TEST(LinkedListTest, RemoveBackOnSingleElement) {
  LinkedList list;
  list.addBack("only");
  list.removeBack();
  EXPECT_TRUE(list.isEmpty());
}

// --- removeValue ---
TEST(LinkedListTest, RemoveValue) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("c");
  list.removeValue("b");
  EXPECT_FALSE(list.contains("b"));
  EXPECT_TRUE(list.contains("a"));
  EXPECT_TRUE(list.contains("c"));
}

TEST(LinkedListTest, RemoveValueNotPresent) {
  LinkedList list;
  list.addBack("a");
  list.removeValue("x"); // Не должен падать
  EXPECT_TRUE(list.contains("a"));
}

// --- removeAfter / removeBefore ---
TEST(LinkedListTest, RemoveAfter) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("c");
  bool ok = list.removeAfter("a");
  EXPECT_TRUE(ok);
  EXPECT_FALSE(list.contains("b"));
}

TEST(LinkedListTest, RemoveBefore) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addBack("c");
  bool ok = list.removeBefore("c");
  EXPECT_TRUE(ok);
  EXPECT_FALSE(list.contains("b"));
}

// --- contains ---
TEST(LinkedListTest, ContainsTrue) {
  LinkedList list;
  list.addBack("hello");
  EXPECT_TRUE(list.contains("hello"));
}

TEST(LinkedListTest, ContainsFalse) {
  LinkedList list;
  list.addBack("hello");
  EXPECT_FALSE(list.contains("world"));
}

// --- clear ---
TEST(LinkedListTest, Clear) {
  LinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.clear();
  EXPECT_TRUE(list.isEmpty());
}

// --- Файловые операции ---
TEST(LinkedListTest, WriteAndReadFile) {
  LinkedList list;
  list.addBack("one");
  list.addBack("two");
  list.addBack("three");

  const std::string fname = "/tmp/ll_test.txt";
  list.writeFile(fname);

  LinkedList list2;
  list2.readFile(fname);

  EXPECT_TRUE(list2.contains("three"));
}

TEST(LinkedListTest, CoverageGaps) {
  LinkedList ll;
  EXPECT_NO_THROW(ll.show());
  ll.removeFront();
  ll.removeBack();
  ll.removeValue("none");
  ll.insertBefore("none", "val");
  ll.removeBefore("none");
  ll.removeAfter("none");

  ll.addBack("1");
  ll.addBack("2");
  EXPECT_NO_THROW(ll.show());
  ll.insertBefore("1", "0");
  ll.removeBefore("0");
  ll.removeBefore("1");
  ll.removeAfter("2");
  ll.removeValue("missing");

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  ll.readFile("/invalid/path.txt");
  ll.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
