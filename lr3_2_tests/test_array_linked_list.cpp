#include "ArrayLinkedList.h"
#include <gtest/gtest.h>

TEST(ArrayLinkedListTest, BasicOperations) {
  ArrayLinkedList list;
  list.addBack("a");
  list.addBack("b");
  list.addFront("c");

  EXPECT_TRUE(list.contains("a"));
  EXPECT_TRUE(list.contains("b"));
  EXPECT_TRUE(list.contains("c"));
  EXPECT_EQ(list.size(), 3);

  list.remove("a");
  EXPECT_FALSE(list.contains("a"));
  EXPECT_EQ(list.size(), 2);
}

TEST(ArrayLinkedListTest, FreeListReusal) {
  ArrayLinkedList list;
  list.addBack("x");
  list.addBack("y");
  list.remove("x");
  list.addBack("z");

  EXPECT_TRUE(list.contains("y"));
  EXPECT_TRUE(list.contains("z"));
  EXPECT_FALSE(list.contains("x"));
  EXPECT_EQ(list.size(), 2);
}

TEST(ArrayLinkedListTest, CoverageGaps) {
  ArrayLinkedList list;
  EXPECT_NO_THROW(list.display());
  list.addFront("1");
  EXPECT_NO_THROW(list.display());

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  list.readFile("/invalid/path.txt");
  list.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
